# AI-Blink Documentation

This directory contains documentation for the AI-Blink ESP32 project using multiple approaches.

## Documentation Options

### 🎯 Option 1: Doxygen (Recommended for ESP32 Projects)

**Why Choose Doxygen:**
- ✅ **Industry Standard** for C/C++ API documentation
- ✅ **ESP-IDF Compatible** - Official ESP32 documentation tool
- ✅ **Actively Maintained** - Regular releases (latest: 1.14.0)
- ✅ **Rich Features** - Diagrams, cross-references, multiple outputs
- ✅ **IDE Integration** - VS Code, CLion, etc. support
- ✅ **Static Generation** - No server required, fast loading

**Usage:**
```bash
# Generate documentation
./generate_docs.sh

# View documentation
open doxygen/html/index.html
```

### 🚀 Option 2: MkDocs + Material (Modern Alternative)

**Why Choose MkDocs:**
- ✅ **Very Active Development** - Frequent updates and modern features
- ✅ **Beautiful UI** - Material Design theme, responsive
- ✅ **Markdown Native** - Easy to write and maintain
- ✅ **Live Preview** - Development server for real-time editing
- ✅ **Git Integration** - Automatic versioning and contributor tracking
- ✅ **Plugin Ecosystem** - Extensive customization options

**Setup:**
```bash
# Install MkDocs and Material theme
pip install mkdocs mkdocs-material mkdocs-git-revision-date-localized mkdocs-git-committers mkdocs-minify-plugin

# Start development server
mkdocs serve

# Build static site
mkdocs build
```

## Recommendation: Use Both! 🎯

For **ESP32 projects**, I recommend using **both approaches**:

### Development Phase
- **Use MkDocs** for user guides, tutorials, and project documentation
- **Faster iteration**, **live preview**, **easier collaboration**

### Production/Release
- **Use Doxygen** for API reference documentation
- **Industry standard**, **ESP-IDF ecosystem compatibility**, **comprehensive code analysis**

## File Structure

```
docs/
├── Doxyfile                    # Doxygen configuration
├── generate_docs.sh           # Doxygen generation script
├── mkdocs.yml                 # MkDocs configuration
├── docs/                      # MkDocs source files
│   ├── index.md              # Main documentation page
│   ├── getting-started/      # Setup guides
│   ├── api/                  # API reference
│   ├── specs/                # Specifications
│   └── examples/             # Usage examples
├── doxygen/                   # Generated Doxygen output (after running)
│   └── html/
└── site/                     # Generated MkDocs output (after building)
```

## Integration with CI/CD

### GitHub Actions Example
```yaml
- name: Generate Documentation
  run: |
    # Generate Doxygen docs
    cd docs && ./generate_docs.sh

    # Build MkDocs site
    mkdocs build

- name: Deploy Documentation
  uses: peaceiris/actions-gh-pages@v3
  with:
    github_token: ${{ secrets.GITHUB_TOKEN }}
    publish_dir: ./docs/site
```

## Custom Styling

Both tools support extensive customization:

- **Doxygen**: Custom CSS, headers, footers, layouts
- **MkDocs**: Themes, plugins, custom CSS/JS, extensive configuration

## Conclusion

**For ESP32 projects like AI-Blink:**

1. **Start with MkDocs** for project documentation (faster, more modern)
2. **Add Doxygen** for API documentation (industry standard, ESP-IDF compatible)
3. **Use both** for comprehensive documentation coverage

This hybrid approach gives you the best of both worlds: modern, beautiful documentation with industry-standard API references that integrate perfectly with the ESP32 ecosystem.

---

**📚 Choose the right tool for the right job!**
