# Writing a Notepatra plugin

A plain C API: no SDK, no build-system lock-in.

Drop a shared library in the `plugins` folder of your Notepatra config directory and restart:
- Linux: `.so` files in `~/.config/notepatra/plugins/`
- macOS: `.dylib` files in `~/Library/Application Support/Notepatra/plugins/`
- Windows: `.dll` files in `%APPDATA%\Notepatra\plugins\`

A plugin must export `notepatra_plugin_name` and `notepatra_plugin_run`; `notepatra_plugin_version`, `notepatra_plugin_author`, `notepatra_plugin_init` and `notepatra_plugin_cleanup` are optional. Plugins appear in the Plugins menu.

> A plugin is native code running inside the editor with your permissions. Read its source before you load it.

## Write your own plugin in 30 seconds

```cpp
// myplugin.cpp
extern "C" {
    const char* notepatra_plugin_name()    { return "My Plugin"; }
    const char* notepatra_plugin_version() { return "1.0"; }
    const char* notepatra_plugin_author()  { return "Your Name"; }

    char* notepatra_plugin_run(const char* text, int len) {
        // Your magic here — transform text, return malloc'd result
        // Return NULL to keep text unchanged
    }
}
```

```bash
# Linux
g++ -shared -fPIC -o myplugin.so myplugin.cpp

# macOS
clang++ -shared -o myplugin.dylib myplugin.cpp

# Windows
cl /LD myplugin.cpp /Fe:myplugin.dll
```

---

[Back to the README](../README.md) · [All guides](README.md) · [notepatra.org/docs](https://notepatra.org/docs.html)
