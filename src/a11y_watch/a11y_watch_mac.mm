// macOS: VoiceOver and Switch Control, as NSWorkspace reports them (both
// key-value observable). Read at the start, on each change, and each time
// the application becomes active.

#include "a11y_watch.h"
#include "np_a11y.h"

#include <QGuiApplication>

#import <AppKit/AppKit.h>

static void npReadAssistiveTech() {
    bool voiceOver = false, switchControl = false;
    NSWorkspace *ws = [NSWorkspace sharedWorkspace];
    if (@available(macOS 10.13, *)) {
        voiceOver = ws.voiceOverEnabled;
        switchControl = ws.switchControlEnabled;
    }
    NpA11y::PlatformAnswer a = NpA11y::platformAnswer();
    a.voiceOver = voiceOver;
    a.switchControl = switchControl;
    NpA11y::setPlatformAnswer(a);
}

@interface NpAssistiveTechObserver : NSObject
@end

@implementation NpAssistiveTechObserver
- (void)observeValueForKeyPath:(NSString *)keyPath
                      ofObject:(id)object
                        change:(NSDictionary *)change
                       context:(void *)context {
    (void)keyPath;
    (void)object;
    (void)change;
    (void)context;
    // On the main thread, where the editors are.
    dispatch_async(dispatch_get_main_queue(), ^{
      npReadAssistiveTech();
    });
}
@end

void NpA11yWatch::start() {
    static bool started = false;
    if (started || !qApp) return;
    started = true;
    npReadAssistiveTech();
    if (@available(macOS 10.13, *)) {
        // Kept for the life of the process, like the workspace it observes.
        NpAssistiveTechObserver *observer = [[NpAssistiveTechObserver alloc] init];
        NSWorkspace *ws = [NSWorkspace sharedWorkspace];
        [ws addObserver:observer forKeyPath:@"voiceOverEnabled" options:0 context:nullptr];
        [ws addObserver:observer forKeyPath:@"switchControlEnabled" options:0 context:nullptr];
    }
    QObject::connect(qApp, &QGuiApplication::applicationStateChanged, qApp,
                     [](Qt::ApplicationState s) {
                         if (s == Qt::ApplicationActive) npReadAssistiveTech();
                     });
}
