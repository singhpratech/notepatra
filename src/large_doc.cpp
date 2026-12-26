// SPDX-License-Identifier: GPL-3.0-or-later

#include "large_doc.h"

#include <QFile>

// Platform headers stay in this one translation unit (windows.h macros).
#if defined(Q_OS_WIN)
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#elif defined(Q_OS_MACOS)
#  include <mach/mach.h>
#  include <mach/mach_host.h>
#  include <unistd.h>
#endif

namespace NpLargeDoc {

qint64 availableMemoryBytes() {
#if defined(Q_OS_WIN)
    MEMORYSTATUSEX st;
    st.dwLength = sizeof(st);
    if (!GlobalMemoryStatusEx(&st)) return -1;
    return qint64(st.ullAvailPhys);
#elif defined(Q_OS_MACOS)
    vm_statistics64_data_t vm;
    mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;
    if (host_statistics64(mach_host_self(), HOST_VM_INFO64,
                          reinterpret_cast<host_info64_t>(&vm), &count) != KERN_SUCCESS)
        return -1;
    const qint64 page = qint64(sysconf(_SC_PAGESIZE));
    if (page <= 0) return -1;
    return (qint64(vm.free_count) + qint64(vm.inactive_count) + qint64(vm.purgeable_count)) * page;
#elif defined(Q_OS_LINUX)
    // MemAvailable is the kernel's own estimate of what can be allocated
    // without swapping (free memory plus reclaimable cache).
    QFile f(QStringLiteral("/proc/meminfo"));
    if (!f.open(QIODevice::ReadOnly)) return -1;
    while (!f.atEnd()) {
        const QByteArray line = f.readLine();
        if (!line.startsWith("MemAvailable:")) continue;
        bool ok = false;
        const qint64 kb = line.mid(13).trimmed().split(' ').value(0).toLongLong(&ok);
        return ok ? kb * 1024 : -1;
    }
    return -1;
#else
    return -1;
#endif
}

}  // namespace NpLargeDoc
