# POPL Assignment 1 - Development Report

## Project Overview
A comprehensive number sorting system with both web-based frontend and C++ backend implementation, featuring multiple input sources and efficient sorting algorithms.

---

## THE TOP LEVEL: Toolchains and Frontend Implementation

### 🌐 Frontend Toolchain
**Technology Stack:**
- **HTML5** - Semantic structure and responsive layout
- **CSS3** - Modern styling with gradient backgrounds, animations, and responsive design
- **Vanilla JavaScript** - Client-side logic, DOM manipulation, and user interactions
- **HTTP Server** - Python's built-in `http.server` module for local development

**Frontend Features:**
- **Multiple Input Methods:**
  - Manual text input (textarea with intelligent parsing)
  - File upload system (.txt, .csv support)
  - Random number generation with customizable parameters
- **Interactive UI Components:**
  - Dynamic input method switching
  - Ascending/Descending sort options
  - Real-time error handling and validation
  - Statistical analysis (count, min, max, average)
- **User Experience Enhancements:**
  - Dark navy blue theme throughout
  - Responsive design for mobile and desktop
  - Keyboard shortcuts (Ctrl+Enter to sort)
  - Smooth animations and transitions
  - Optimized display for large datasets (truncation with ellipsis)

**Deployment:**
- Local HTTP server on port 8000
- GitHub repository hosting
- Direct browser access without external dependencies

---

## THE BASE: Programming Languages and Core Components

### 🔧 Backend Implementation (C++)
**Core Language Choice: C++17**
- **Rationale:** High performance, memory control, and rich standard library
- **Standard Library Usage:** STL containers, algorithms, and I/O streams

**Input/Output Architecture:**
```cpp
// Abstract polymorphic input system
class InputSource {
public:
    virtual bool hasNext() = 0;
    virtual int getNext() = 0;
    virtual void reset() = 0;
};
```

**Input Source Implementations:**
1. **KeyboardInput:** Interactive console input with multi-line support
2. **FileInput:** Stream-based file reading with automatic parsing
3. **NetworkInput:** TCP socket server for network-based data input

**Sorting Algorithms:**
1. **In-Memory Sorting:**
   - Uses `std::sort()` (typically Introsort - hybrid of quicksort, heapsort, and insertion sort)
   - Time Complexity: O(n log n) average and worst case
   - Space Complexity: O(log n) for recursion stack

2. **External Sorting:**
   - Multi-way merge sort for datasets larger than available memory
   - Chunk-based processing with configurable memory limits
   - Uses priority queue for efficient k-way merging
   - Time Complexity: O(n log n) with reduced memory footprint

**Data Processing Pipeline:**
```
Input Source → Data Validation → Sorting Engine → Output Formatter
```

### 🎨 Frontend Implementation (Web Technologies)
**Language Choice: JavaScript (ES6+)**
- **Rationale:** Native browser support, no compilation needed, rich DOM APIs

**Input Processing:**
- **Regular Expression Parsing:** `/[,\s\n\t]+/` for flexible delimiter support
- **Data Validation:** Type checking, range validation, and error reporting
- **Memory Management:** Client-side limitation to 10,000 numbers for performance

**Sorting Implementation:**
```javascript
// JavaScript native sort with custom comparator
const sortedNumbers = [...numbers].sort((a, b) => {
    return sortOrder === 'asc' ? a - b : b - a;
});
```

### 📊 Pre and Post Processing

**Preprocessing:**
- **Input Sanitization:** Whitespace removal, delimiter normalization
- **Data Validation:** Numeric validation, boundary checking
- **Format Conversion:** String to numeric conversion with error handling

**Postprocessing:**
- **Statistical Analysis:** Automatic calculation of min, max, average, count
- **Output Formatting:** Intelligent truncation for large datasets
- **Results Visualization:** Statistics display with visual formatting

---

## THE MANUFACTURING: Development Process and Tools

### 🛠️ IDE and Development Environment
**Primary IDE: Cursor**
- **Features Utilized:**
  - Intelligent code completion
  - Integrated terminal for Git operations
  - Live file editing with syntax highlighting
  - Multi-language support (C++, HTML, CSS, JavaScript)

**Supporting Tools:**
- **Git:** Version control with GitHub integration
- **Python HTTP Server:** Local development server
- **Browser DevTools:** Frontend debugging and testing

### 🔄 Development and Testing Cycle

**Phase 1: Backend Development**
1. **Architecture Design:** Abstract base classes for extensible input sources
2. **Core Implementation:** Sorting algorithms and data structures
3. **Testing:** Console-based testing with various input sources
4. **Optimization:** Memory management and performance tuning

**Phase 2: Frontend Development**
1. **UI Design:** Modern, responsive interface with dark navy theme
2. **JavaScript Logic:** Client-side sorting and data processing
3. **Integration Testing:** Cross-browser compatibility testing
4. **User Experience:** Interactive features and error handling

**Phase 3: Integration and Deployment**
1. **Code Review:** Architecture validation and code quality checks
2. **Documentation:** Inline comments and API documentation
3. **Git Workflow:** Version control with meaningful commit messages
4. **Deployment:** GitHub repository setup and HTTP server configuration

### 🧪 Testing Strategy

**Unit Testing:**
- **Input Validation:** Testing various input formats and edge cases
- **Sorting Accuracy:** Verification of algorithm correctness
- **Error Handling:** Exception testing and graceful failure modes

**Integration Testing:**
- **Frontend-Backend Communication:** API endpoint testing
- **Cross-Platform Compatibility:** Windows/macOS/Linux testing
- **Performance Testing:** Large dataset handling and memory usage

**User Acceptance Testing:**
- **Usability Testing:** Interface intuitiveness and workflow efficiency
- **Responsive Design:** Mobile and desktop layout validation
- **Accessibility:** Keyboard navigation and screen reader compatibility

### 📈 Development Metrics

**Code Metrics:**
- **Total Lines of Code:** 975 lines
- **Languages:** 4 (C++, HTML, CSS, JavaScript)
- **Files:** 2 main implementation files
- **Functions/Methods:** 25+ distinct functions

**Development Timeline:**
1. **Planning and Design:** Architecture decisions and technology selection
2. **Backend Implementation:** Core sorting logic and input systems
3. **Frontend Development:** User interface and client-side logic
4. **Testing and Refinement:** Bug fixes and performance optimization
5. **Documentation and Deployment:** Final polishing and repository setup

### 🎯 Key Implementation Decisions

**Object-Oriented Design:**
- Polymorphic input sources for extensibility
- RAII principles for resource management
- Abstract interfaces for future enhancements

**Performance Optimizations:**
- External sorting for memory-constrained environments
- Client-side processing to reduce server load
- Efficient data structures (vectors, priority queues)

**User Experience Focus:**
- Multiple input methods for different use cases
- Real-time feedback and error reporting
- Responsive design for universal accessibility

---

## Conclusion

This project demonstrates a comprehensive approach to software development, combining modern web technologies with efficient C++ backend implementation. The architecture supports scalability, maintainability, and user-friendly operation across multiple platforms and input sources.

**Repository:** [https://github.com/HarshBPGC/POPL-Assignment1](https://github.com/HarshBPGC/POPL-Assignment1)
