# Doxygen Viewing Quick Reference

## 🎯 Method 1: Hover Preview (Fastest)
1. **Write or place cursor** on any documented function
2. **Hover** over the function name
3. **VS Code shows** formatted documentation tooltip

## 📖 Method 2: IntelliSense (Detailed)
1. **Start typing** function name
2. **IntelliSense popup** shows documentation
3. **Arrow keys** to navigate, **Enter** to select

## 🔍 Method 3: Peek Definition
1. **Right-click** function name
2. **Select "Peek Definition"**
3. **See function + documentation** in side panel

## 🌐 Method 4: Generate HTML Docs
```bash
# In terminal
cd docs
./generate_docs.sh

# View in browser
open doxygen/html/index.html
```

## 📋 Method 5: Command Palette
```
Ctrl+Shift+P → "Doxygen: Show Documentation"
```

## 🎨 Method 6: Syntax Highlighting
- **Doxygen comments** are highlighted in special colors
- **Commands** (`@brief`, `@param`, etc.) are emphasized
- **Formatting errors** are visually indicated

## ⚡ Method 7: Error Detection
- **Red squiggles** under malformed Doxygen syntax
- **Hover over errors** for correction suggestions
- **Auto-fix** available for common issues

---

**💡 Pro tip: Use Method 1 (hover) for quick reference while coding!**
