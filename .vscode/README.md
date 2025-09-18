# VS Code Configuration for AI-Blink

This directory contains VS Code configuration files optimized for AI-Blink development and documentation standards.

## 🚀 **Quick Setup**

### **1. Install Recommended Extensions**
When you open this project in VS Code, you'll be prompted to install the recommended extensions. Click "Install All" to get the full development experience.

### **2. Automatic Configuration**
The `settings.json` file will automatically configure your workspace with optimal settings for:
- ✅ Doxygen documentation generation
- ✅ ESP32 C/C++ development
- ✅ Markdown editing and preview
- ✅ Code formatting and linting

## 🛠️ **Key Extensions for Documentation**

### **🎯 Doxygen Documentation Generator (`cschlosser.doxdocgen`)**
**Essential for our documentation standards!**

#### **Usage:**
```c
// Place cursor above function and use:
// Ctrl+Alt+D (Windows/Linux) or Cmd+Alt+D (Mac)
// Or use Command Palette: "Doxygen: Generate Documentation"

void my_function(int param) {
    // Cursor here - generates full Doxygen comment above
}
```

#### **Generated Output:**
```c
/**
 * @brief
 *
 * @param param
 */
void my_function(int param) {
    // Your code here
}
```

### **📚 Doxygen Language Support (`bbenoist.Doxygen`)**
- ✅ Syntax highlighting for Doxygen comments
- ✅ Error detection in documentation
- ✅ Preview documentation on hover
- ✅ Auto-completion for Doxygen commands

### **💬 Better Comments (`aaron-bond.better-comments`)**
**Enhances comment visibility with our standards:**

```c
// ! CRITICAL: This is a critical comment (red)
// ? TODO: This is a question or TODO (blue)
// // HACK: This is a hack/strikethrough (gray)
// * HIGHLIGHT: This is a highlight (yellow)
```

## 📝 **Documentation Workflow**

### **1. Write Code First**
```c
static void init_gpio(void) {
    // GPIO initialization logic
}
```

### **2. Generate Documentation**
- Place cursor above function
- Use `Ctrl+Alt+D` (or `Cmd+Alt+D` on Mac)
- Extension generates Doxygen template

### **3. Fill in Details**
```c
/**
 * @brief Initialize GPIO pins for LED and button operation
 *
 * Configures the GPIO pins for the LED output and button input according to
 * the hardware specifications. Sets up proper pin modes, pull-up/down resistors,
 * and interrupt configurations.
 */
static void init_gpio(void) {
    // GPIO initialization logic
}
```

### **4. View Documentation (Multiple Ways)**

#### **🎯 Method A: Hover Preview (Fastest)**
- **Hover** over any function name
- **VS Code shows** formatted documentation tooltip
- **Perfect for** quick reference while coding

#### **📖 Method B: IntelliSense**
- **Start typing** function name
- **Popup shows** documentation with parameters
- **Use arrow keys** to navigate suggestions

#### **🔍 Method C: Peek Definition**
- **Right-click** function name → **"Peek Definition"**
- **Side panel** shows function + full documentation
- **Great for** detailed review

#### **🌐 Method D: Generate HTML**
```bash
cd docs && ./generate_docs.sh
open doxygen/html/index.html
```

## 🎨 **Visual Feedback**

### **Syntax Highlighting**
- ✅ **Doxygen comments** in special colors
- ✅ **Commands** (`@brief`, `@param`) emphasized
- ✅ **Formatting errors** visually indicated

### **Error Detection**
- 🔴 **Red squiggles** for malformed syntax
- 💡 **Hover for suggestions** to fix errors
- ⚡ **Auto-fix** for common issues

## 🎨 **Visual Enhancements**

### **Rulers for Code Formatting**
- **80 chars**: General code width limit
- **100 chars**: Extended width for documentation
- **120 chars**: Maximum line length

### **Whitespace Rendering**
- Shows boundary spaces
- Highlights control characters
- Improves code readability

## 🔧 **ESP32-Specific Features**

### **Include Paths**
Automatically configured for ESP-IDF:
- ✅ Main source directory
- ✅ Component directories
- ✅ ESP-IDF component paths

### **Compiler Settings**
- ✅ ESP32-specific defines
- ✅ Xtensa compiler path
- ✅ Platform-specific configurations

## 📊 **Productivity Features**

### **File Associations**
- ✅ `.md` files open as Markdown
- ✅ `Doxyfile` recognized as properties
- ✅ `CMakeLists.txt` syntax highlighted

### **Search Exclusions**
Automatically excludes:
- ✅ Build directories
- ✅ SDK configuration files
- ✅ Git and dependency folders

## 🚀 **Advanced Usage**

### **Command Palette Shortcuts**
```
"Doxygen: Generate Documentation" - Generate docs for current function
"Doxygen: Generate File Documentation" - Generate file header docs
"Markdown: Preview" - Live preview of Markdown files
```

### **Custom Keybindings** (Pre-configured)**
We've set up optimized keybindings in `.vscode/keybindings.json`:

```json
{
    "ctrl+alt+d": "Generate function documentation",
    "ctrl+alt+f": "Generate file documentation", 
    "ctrl+alt+s": "Generate setter documentation",
    "ctrl+alt+g": "Generate getter documentation"
}
```

**💡 Pro tip: Use `Ctrl+Alt+D` immediately after writing function signatures!**

## 📚 **Learning Resources**

- [Doxygen Manual](https://www.doxygen.nl/manual/)
- [ESP-IDF Documentation](https://docs.espressif.com/projects/esp-idf/)
- [VS Code Documentation](https://code.visualstudio.com/docs)

## 🎯 **Best Practices**

1. **Generate docs immediately** after writing function signatures
2. **Use hover preview** to validate documentation formatting
3. **Keep documentation current** with code changes
4. **Follow the established patterns** from existing code
5. **Use Better Comments** for important annotations

---

**🎉 Your VS Code environment is now optimized for professional ESP32 documentation and development!**

**The extensions and settings will help you maintain our high documentation standards effortlessly!** ✨📚
