# Contributing to AI-Blink

Thank you for your interest in contributing to AI-Blink! This document provides guidelines and information for contributors.

## 📋 Table of Contents

- [Code of Conduct](#code-of-conduct)
- [Getting Started](#getting-started)
- [Development Workflow](#development-workflow)
- [Coding Standards](#coding-standards)
- [Testing Guidelines](#testing-guidelines)
- [Documentation](#documentation)
- [Submitting Changes](#submitting-changes)
- [AI Code Generation Process](#ai-code-generation-process)

## 🤝 Code of Conduct

This project follows a code of conduct to ensure a welcoming environment for all contributors. By participating, you agree to:

- Be respectful and inclusive
- Focus on constructive feedback
- Accept responsibility for mistakes
- Show empathy towards other contributors
- Help create a positive community

## 🚀 Getting Started

### Prerequisites
- ESP-IDF v5.5.1 or later
- Adafruit HUZZAH32 ESP32 Feather Board (or compatible ESP32 board)
- Git for version control
- Serial terminal (for monitoring/debugging)

### Development Setup
```bash
# Clone the repository
git clone https://github.com/rnaszcyn/ai-blink.git
cd ai-blink

# Set up ESP-IDF environment
export IDF_PATH=/path/to/esp-idf
source $IDF_PATH/export.sh

# Verify setup
idf.py --version

# Build the project
idf.py build
```

## 🔄 Development Workflow

### 1. Choose an Issue
- Check [GitHub Issues](https://github.com/rnaszcyn/ai-blink/issues) for open tasks
- Look for issues labeled `good first issue` or `help wanted`
- Comment on the issue to indicate you're working on it

### 2. Create a Branch
```bash
# Create and switch to a feature branch
git checkout -b feature/your-feature-name
# or
git checkout -b fix/issue-number-description
```

### 3. Make Changes
- Follow the [AI Code Generation Process](#ai-code-generation-process)
- Update specifications if functionality changes
- Add tests for new features
- Update documentation

### 4. Test Your Changes
```bash
# Build the project
idf.py build

# Flash to your board
idf.py flash

# Monitor serial output
idf.py monitor
```

### 5. Commit and Push
```bash
# Stage your changes
git add .

# Commit with descriptive message
git commit -m "feat: add new LED pattern with breathing effect

- Implements sine wave breathing algorithm
- Adds configurable timing parameters
- Updates documentation and specifications"

# Push to your branch
git push origin feature/your-feature-name
```

### 6. Create Pull Request
- Go to [GitHub Pull Requests](https://github.com/rnaszcyn/ai-blink/pulls)
- Create a new pull request
- Fill out the pull request template
- Reference any related issues

## 📝 Coding Standards

### ESP-IDF Conventions
- Follow ESP-IDF coding style guidelines
- Use consistent naming conventions
- Include appropriate header guards
- Document functions with Doxygen-style comments

### Code Structure
```c
/*
 * Brief description of function
 * @param param1 Description of parameter
 * @return Description of return value
 */
static esp_err_t function_name(type_t param1)
{
    // Function implementation
    // Use meaningful variable names
    // Add comments for complex logic
    // Check error conditions
}
```

### Commit Message Format
```
type(scope): description

[optional body]

[optional footer]
```

**Types:**
- `feat`: New feature
- `fix`: Bug fix
- `docs`: Documentation
- `style`: Code style changes
- `refactor`: Code refactoring
- `test`: Testing
- `chore`: Maintenance

**Examples:**
```
feat: add pulse fade pattern with sine wave breathing
fix: resolve GPIO 0 reset issue by using GPIO 12
docs: update coding specifications with PWM details
```

## 🧪 Testing Guidelines

### Unit Testing
- Test individual functions in isolation
- Verify edge cases and error conditions
- Use ESP-IDF test framework when possible

### Integration Testing
- Test complete system functionality
- Verify hardware interactions
- Test timing-critical operations

### Hardware Testing
- Test on actual ESP32 hardware when possible
- Verify GPIO pin functionality
- Test power consumption
- Validate timing accuracy

### Performance Testing
- Measure response times
- Monitor resource usage (CPU, memory)
- Test under various conditions

## 📚 Documentation

### Code Documentation
- Use Doxygen-style comments for functions
- Document parameters and return values
- Explain complex algorithms
- Include usage examples

### Specification Updates
- Update `Specs/FunctionalSpec.md` for new requirements
- Update `Specs/CodingSpec.md` for implementation changes
- Document hardware constraints and limitations
- Update timing specifications

### README Updates
- Update feature descriptions
- Add new build instructions
- Document new command-line options
- Update troubleshooting guides

## 🔄 AI Code Generation Process

### ⚠️ CRITICAL: Error Resolution Protocol

**BEFORE attempting to solve ANY error:**
1. **🔍 Check `Specs/AIGenLessonsLearned.md`** for similar issues
2. **🔎 Search by error type:** compilation, runtime, hardware, timing, etc.
3. **✅ If solution exists:** Apply documented fix immediately
4. **🔧 If solution doesn't exist:** Solve problem, then document

**AFTER solving any error:**
1. **📋 Document in `Specs/AIGenLessonsLearned.md`** using exact format:
   ```
   ### Error: [Specific Error Name]
   **Date:** [YYYY-MM-DD]
   **Context:** [What was being implemented]
   **Problem:** [Detailed description]
   **Root Cause:** [Why it occurred]
   **Solution:** [How it was fixed]
   **Prevention:** [How to avoid in future]
   **Impact:** [Effect on AI generation accuracy]
   ```
2. **🔄 Update specifications** if error reveals gaps
3. **✅ Test fix** and document validation steps

### AI-Assisted Development
- Use AI tools for initial code generation
- Always verify AI-generated code on hardware
- Document any AI assistance in commit messages
- Update `Specs/AIGenLessonsLearned.md` with new learnings

## 📤 Submitting Changes

### Pull Request Process
1. **Fork** the repository
2. **Create** a feature branch
3. **Make** your changes
4. **Test** thoroughly
5. **Update** documentation
6. **Commit** with clear messages
7. **Push** to your fork
8. **Create** pull request

### Pull Request Requirements
- ✅ **Title**: Clear, descriptive title
- ✅ **Description**: Detailed explanation of changes
- ✅ **Tests**: Include tests or testing instructions
- ✅ **Documentation**: Update relevant docs
- ✅ **Specifications**: Update specs if needed
- ✅ **Breaking Changes**: Document any breaking changes

### Review Process
- Maintainers will review your PR
- Address any requested changes
- Once approved, your PR will be merged
- Your contribution will be acknowledged

## 🎯 Types of Contributions

### Code Contributions
- Bug fixes
- New features
- Performance improvements
- Code refactoring

### Documentation
- README updates
- Specification improvements
- Tutorial creation
- API documentation

### Testing
- Unit tests
- Integration tests
- Hardware testing
- Performance benchmarks

### Research & Analysis
- Hardware compatibility testing
- Performance optimization
- Security analysis
- Code quality improvements

## 📞 Getting Help

- **Issues**: [GitHub Issues](https://github.com/rnaszcyn/ai-blink/issues)
- **Discussions**: [GitHub Discussions](https://github.com/rnaszcyn/ai-blink/discussions)
- **Documentation**: Check the specification files first

## 🙏 Recognition

All contributors will be:
- Listed in the project README
- Acknowledged in release notes
- Recognized for their contributions

Thank you for contributing to AI-Blink! 🚀
