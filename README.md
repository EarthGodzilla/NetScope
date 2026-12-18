# NetScope – Real-Time Network Traffic Monitor

NetScope is a Windows-based network monitoring application built with C++ and Python. It collects network usage statistics from active network interfaces, records download and upload activity, exports measurements to a CSV file, and visualizes network performance using Python and Matplotlib.

The project combines C++ for collecting system-level network statistics with Python for processing, summarizing, and visualizing the collected data.

## Features

- **Network Monitoring:** Collects network activity statistics from active Windows network interfaces.
- **Download and Upload Tracking:** Measures incoming and outgoing network traffic.
- **Custom Monitoring Duration:** Allows users to select a monitoring period between 1 second and 24 hours.
- **CSV Data Export:** Automatically saves collected measurements to a CSV file.
- **Network Usage Summary:** Calculates total downloaded and uploaded data.
- **Data Visualization:** Generates a graph displaying download and upload speeds over time.
- **Windows Integration:** Uses the Windows IP Helper API to retrieve network interface statistics.
- **Modular Design:** Separates network data collection and visualization into two programs.

## Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Network monitoring and data collection |
| Python 3 | Data processing and visualization |
| Windows IP Helper API | Retrieves network interface statistics |
| Pandas | Reads and processes CSV data |
| Matplotlib | Generates network usage graphs |
| MSYS2 / MinGW-w64 | C++ compilation |
| PyInstaller (optional) | Packages the Python visualizer as an executable |

## Project Structure

```text
NetScope/
├── realTimeNetAnalyzer2.cpp
│   └── C++ network monitoring source
├── realTimeVisualizer.py
│   └── Python data processing and visualization
├── NetScope.exe
│   └── Compiled C++ executable
├── NetScopeVisualizer.exe
│   └── Optional packaged Python executable
├── NetScope.ico
│   └── Application icon
├── output/
│   └── network_usage.csv
└── README.md
```

Some files and folders are generated during compilation or execution and may not be present in a fresh clone.

## Requirements

### Operating System
- Windows 10 or Windows 11.

### C++ Requirements
- A C++17-compatible compiler.
- Windows SDK headers and libraries.
- MSYS2 with MinGW-w64 (UCRT64 recommended).

### Python Requirements
- Python 3.10 or newer.
- Pandas.
- Matplotlib.

## Installation

### 1. Clone the Repository

Open Command Prompt and run:

```bash
git clone https://github.com/EarthGodzilla/NetScope.git
```

Navigate into the project directory:

```bash
cd NetScope
```

### 2. Install Python Dependencies

```bash
py -m pip install pandas matplotlib
```

### 3. Compile the C++ Program

Using an MSYS2 UCRT64 terminal with the required compiler and Windows SDK headers, compile the source:

```bash
g++ -std=c++17 realTimeNetAnalyzer2.cpp -o NetScope.exe -liphlpapi -lws2_32
```

This creates `NetScope.exe`. Keep the executable in the same directory as `realTimeVisualizer.py`.

## Usage

NetScope can be operated through the C++ monitor directly or through the Python visualization program.

### Option 1: Run the C++ Network Monitor

Run:

```bash
NetScope.exe
```

The program asks whether you want to use a custom monitoring duration.

Example:

```text
Do you want a custom duration? (y/n): y
Duration must be between 1 and 86400 seconds.
Enter duration in seconds: 60
```

If you select `n`, the default monitoring duration is 60 seconds.

During collection, NetScope displays download and upload speeds:

```text
NetScope - Live Network Monitor

Collecting Windows network statistics for 60 seconds.
Press Ctrl+C to stop early.

Sample 1/60 | Download: 2.450 Mbps | Upload: 0.825 Mbps
Sample 2/60 | Download: 3.120 Mbps | Upload: 1.050 Mbps
Sample 3/60 | Download: 1.875 Mbps | Upload: 0.620 Mbps
```

The values above are illustrative examples, not benchmark results.

When collection finishes, measurements are saved to:

```text
output/network_usage.csv
```

### Option 2: Run the Python Visualizer

Run:

```bash
py realTimeVisualizer.py
```

The Python program:

1. Locates and runs `NetScope.exe`.
2. Waits for network monitoring to finish.
3. Reads the generated CSV file using Pandas.
4. Calculates total download and upload usage.
5. Displays a network usage summary.
6. Generates a graph showing download and upload speeds over time.

Example summary:

```text
NETWORK USAGE SUMMARY
---------------------
Total downloaded:  15,250,000 bytes
Total uploaded:     4,500,000 bytes
Download:           15.250 MB
Upload:              4.500 MB
Measurements:             60
```

The values above are illustrative examples. After processing the measurements, Matplotlib displays a graph comparing download and upload speeds throughout the monitoring session.

## CSV Output Format

NetScope creates a CSV file containing the collected network measurements.

**File location:**

```text
output/network_usage.csv
```

The CSV contains these columns:

| Column | Description |
|---|---|
| `timestamp` | Elapsed monitoring time in seconds |
| `download_bytes` | Downloaded bytes during the sampling interval |
| `upload_bytes` | Uploaded bytes during the sampling interval |
| `download_mbps` | Download speed in megabits per second |
| `upload_mbps` | Upload speed in megabits per second |

Measurements are collected approximately once per second.

## How It Works

NetScope uses two programs that work together.

### C++ – Network Data Collection

The C++ program uses the Windows IP Helper API, specifically `GetIfTable2()`, to retrieve network statistics from available interfaces.

It:

- Retrieves network interface statistics.
- Excludes software loopback interfaces.
- Ignores interfaces that are not operational.
- Tracks incoming and outgoing byte counters.
- Calculates changes in network traffic between samples.
- Converts byte measurements into megabits per second.
- Records measurements in a CSV file.

The program uses `std::chrono` and `std::this_thread` to manage sampling intervals and monitoring duration.

### Python – Data Processing and Visualization

The Python program processes the collected data using Pandas and Matplotlib.

It:

- Executes the compiled C++ program.
- Reads the generated CSV file.
- Validates the required CSV columns.
- Calculates total downloaded and uploaded data.
- Displays a usage summary.
- Plots download and upload speeds over time.

This separation allows the network monitoring and visualization components to operate independently.

## Network Speed Calculations

NetScope calculates network throughput by comparing the current network interface counters against the previous sample.

**Bytes transferred:**

```text
Current Bytes - Previous Bytes
```

**Speed conversion to Mbps:**

```text
(Bytes Transferred × 8) / 1,000,000
```

The program uses decimal megabits per second (Mbps).

## Limitations

- Currently designed for Windows operating systems.
- Uses Windows network interface statistics rather than packet-level network capture.
- Measures aggregate traffic across eligible active network interfaces.
- Does not identify individual applications responsible for network traffic.
- Does not inspect packet contents or network communications.
- Collects measurements approximately once per second.
- The Python visualization component requires the compiled C++ executable.
- The CSV output is overwritten when a new monitoring session begins.

## Future Improvements

Potential improvements for future versions include:

- [ ] Add a graphical user interface (GUI).
- [ ] Display continuously updating network graphs.
- [ ] Track individual network interfaces.
- [ ] Add historical network usage tracking.
- [ ] Export additional statistics and reports.
- [ ] Add configurable sampling intervals.
- [ ] Implement network usage alerts and thresholds.
- [ ] Improve visualization with additional charts.
- [ ] Add support for Linux operating systems.
- [ ] Improve error handling and logging.

## Author

**Simeon Branch-Eason**

GitHub: [@EarthGodzilla](https://github.com/EarthGodzilla)

## License

This project is currently available for educational and portfolio purposes. A formal open-source license can be added when one is selected.
