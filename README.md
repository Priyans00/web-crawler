# Web Crawler

A configurable, scalable web crawler written in C using `libcurl` for HTTP requests and `libxml2` for HTML parsing.

## 🚀 Features

- **Modular Architecture**: Clean separation of concerns with dedicated modules for each functionality
- **Breadth-First Crawling**: FIFO queue-based frontier for systematic crawling
- **URL Management**: Hash-based visited set to prevent duplicate crawls
- **Link Graph**: Tracks relationships between pages
- **Configurable Settings**: Customizable depth, page limits, and delays
- **Content Storage**: Saves downloaded HTML pages to disk
- **Error Handling**: Robust error checking and reporting

## 📁 Project Structure

```
web-crawler/
│
├── include/                 # Header files
│   ├── crawler.h           # Main crawler structures and prototypes
│   ├── fetch.h             # HTTP fetching with libcurl
│   ├── parse.h             # HTML parsing with libxml2
│   ├── frontier.h          # URL queue management
│   ├── visited.h           # Visited URL tracking
│   ├── storage.h           # Page content storage
│   ├── linkgraph.h         # Link graph representation
│   └── utils.h             # Utility functions
│
├── src/                    # Source files
│   ├── main.c              # Entry point and orchestration
│   ├── fetch.c             # HTTP request implementation
│   ├── parse.c             # HTML parsing implementation
│   ├── frontier.c          # URL queue implementation
│   ├── visited.c           # Visited set with hash table
│   ├── storage.c           # File storage implementation
│   ├── linkgraph.c         # Link graph implementation
│   └── utils.c             # Utility function implementations
│
├── data/                   # Data storage
│   ├── pages/              # Downloaded HTML files
│   └── links/              # Link graph output
│
├── build/                  # Compiled object files (generated)
│
├── Makefile                # Build configuration
└── README.md               # This file
```

## 🔧 Dependencies

This project requires the following libraries:

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install -y libcurl4-openssl-dev libxml2-dev pkg-config build-essential
```

### macOS
```bash
brew install curl libxml2 pkg-config
```

### Windows (MSYS2/MinGW)
```bash
pacman -S mingw-w64-x86_64-curl mingw-w64-x86_64-libxml2 mingw-w64-x86_64-pkg-config
```

## 🛠️ Building

### Check Dependencies
```bash
make check-deps
```

### Build the Crawler
```bash
make
```

This will:
- Create necessary directories (`build/`, `data/pages/`, `data/links/`)
- Compile all source files
- Link the executable (`crawler`)

### Clean Build Artifacts
```bash
make clean      # Remove build files only
make cleanall   # Remove build files and downloaded data
```

## 🏃 Running

### Basic Usage
```bash
# Run with default URL (http://example.com)
./crawler

# Run with custom URL
./crawler http://example.com

# Using make targets
make run                              # Run with default URL
make run-url URL=http://example.com   # Run with custom URL
```

### Example Output
```
╔════════════════════════════════════════╗
║     Web Crawler v1.0                   ║
║     Educational Purpose Only           ║
╚════════════════════════════════════════╝

========================================
Initializing Web Crawler
========================================
Max Depth: 3
Max Pages: 100
Delay: 1000 ms
Output Dir: ./data/pages
========================================

[FETCH] Initializing libcurl...
[PARSE] Initializing libxml2 parser...
[FRONTIER] Initializing URL frontier...
[VISITED] Initializing visited URL set...
[STORAGE] Initializing storage system...
[LINKGRAPH] Initializing link graph...

========================================
Starting Crawl
========================================
Seed URL: http://example.com
========================================

...
```

## ⚙️ Configuration

Edit the settings in `src/main.c` or modify the `create_default_settings()` function:

```c
CrawlSettings* create_default_settings(void) {
    CrawlSettings *settings = malloc(sizeof(CrawlSettings));
    
    settings->max_depth = 3;           // Maximum crawl depth
    settings->max_pages = 100;         // Maximum number of pages
    settings->delay_ms = 1000;         // Delay between requests (ms)
    settings->respect_robots = true;   // Respect robots.txt (TODO)
    settings->user_agent = "WebCrawler/1.0";
    settings->output_dir = "./data/pages";
    
    return settings;
}
```

## 🧩 Module Overview

### 1. **crawler.h/main.c** - Core Orchestration
- Initializes all modules
- Manages crawl loop
- Coordinates between components

### 2. **fetch.h/fetch.c** - HTTP Fetching
- Downloads web pages using `libcurl`
- Handles HTTP responses and status codes
- Manages memory for page content

### 3. **parse.h/parse.c** - HTML Parsing
- Extracts links from HTML using `libxml2`
- Resolves relative URLs to absolute URLs
- Uses XPath for efficient link extraction

### 4. **frontier.h/frontier.c** - URL Queue
- FIFO queue for breadth-first crawling
- Tracks URL depth for depth limiting
- Efficient add/remove operations

### 5. **visited.h/visited.c** - Visited Set
- Hash table for O(1) lookup
- Prevents revisiting URLs
- Memory-efficient storage

### 6. **storage.h/storage.c** - Content Storage
- Saves HTML to disk
- Creates safe filenames from URLs
- Manages output directory structure

### 7. **linkgraph.h/linkgraph.c** - Link Graph
- Tracks page relationships
- Exports graph in text format
- Useful for analysis and visualization

### 8. **utils.h/utils.c** - Utilities
- URL normalization and validation
- String manipulation helpers
- Domain extraction

## 📊 Output

### Downloaded Pages
HTML files are saved in `data/pages/` with sanitized filenames:

```
data/pages/
├── http___example_com.html
├── http___example_com_page1.html
└── http___example_com_page2.html
```

### Link Graph
The link graph is saved in `data/links/linkgraph.txt`:

```
# Link Graph
# Format: SOURCE -> TARGET
# Total Edges: 42

http://example.com -> http://example.com/page1
http://example.com -> http://example.com/page2
http://example.com/page1 -> http://example.com/page3
...
```

## 🔍 How It Works

1. **Initialization**: All modules are initialized with default settings
2. **Seeding**: The seed URL is added to the frontier queue
3. **Crawl Loop**:
   - Dequeue next URL from frontier
   - Check if already visited (skip if yes)
   - Check depth limit (skip if exceeded)
   - Fetch the page using libcurl
   - Parse HTML and extract links using libxml2
   - Normalize extracted URLs
   - Store page content to disk
   - Update link graph
   - Add new URLs to frontier
   - Sleep for configured delay
4. **Cleanup**: All resources are freed and link graph is saved

## 🎯 Future Enhancements

- [ ] Robots.txt support
- [ ] Multi-threading for parallel crawling
- [ ] Bloom filter for visited URLs (memory efficiency)
- [ ] Priority queue for intelligent crawling
- [ ] Politeness policies per domain
- [ ] Regular expression-based URL filtering
- [ ] Database storage (SQLite)
- [ ] Incremental crawling
- [ ] JavaScript rendering (headless browser)

## ⚠️ Disclaimer

This web crawler is for **educational purposes only**. Always:
- Respect websites' `robots.txt` files
- Implement appropriate delays between requests
- Avoid overwhelming servers with requests
- Follow applicable laws and website terms of service
- Use responsibly and ethically

## 📝 License

This project is provided as-is for educational purposes.

## 🤝 Contributing

This is an educational project demonstrating web crawling concepts in C. Feel free to fork and extend it for learning purposes.

---
