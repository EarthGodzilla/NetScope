#add starts info
#make a python exicutable, so i can have the charts show up, i should be able to have favicons to

# NetScope - Version 2
# Runs the C++ Windows network monitor and graphs the collected measurements.

from pathlib import Path
import subprocess
import sys

import matplotlib.pyplot as plt
import pandas as pd

#used when part of component, befor py executable
#PROJECT_FOLDER = Path(__file__).resolve().parent
if getattr(sys, "frozen", False):
    PROJECT_FOLDER = Path(sys.executable).resolve().parent
else:
    PROJECT_FOLDER = Path(__file__).resolve().parent#new for py executable, so it can find the .exe file and output folder

PROGRAM = PROJECT_FOLDER / "NetScope.exe"
RESULTS_FOLDER = PROJECT_FOLDER / "output"
RESULTS_FILE = RESULTS_FOLDER / "network_usage.csv"


def main():
    #this is the time in seconds if you want to change it change this. aka 60 seconds is 1 minute, 600 is 10, 3600 seconds is 1 hour, 86400 seconds is 24 hours
    duration = 60

    if len(sys.argv) > 1:
        try:
            duration = int(sys.argv[1])
        except ValueError:
            raise SystemExit("Usage: py realTimeNetAnalyzer.py [duration_seconds]")

    if duration < 1 or duration > 86400:#truncated so it does not take forever. You can cahange it if needed though
        raise SystemExit("Duration must be between 1 and 86400 seconds.")

    if not PROGRAM.exists():
        raise SystemExit(
            "Cannot find NetScope.exe. Compile realTimeNetAnalyzer2.cpp first. "
            "See README.md for instructions."
        )

    RESULTS_FOLDER.mkdir(exist_ok=True)

    print("Starting NetScope's Windows network monitor...\n")

    #runs .exe file 
    # Shows the C++ program's progress in this Command Prompt window.
    process = subprocess.Popen( # had ''',str(duration)''' also
        [str(PROGRAM)],
        cwd=PROJECT_FOLDER
    )
    return_code = process.wait()

    if return_code != 0:
        raise SystemExit("The C++ network monitor Failed.")

    if not RESULTS_FILE.exists():
        raise SystemExit("The C++ program failed to create the results CSV.")

    data = pd.read_csv(RESULTS_FILE)

    required_columns = {#change this if you name them something else
        "timestamp",
        "download_bytes",
        "upload_bytes",
        "download_mbps",
        "upload_mbps",
    }

    if not required_columns.issubset(data.columns):
        raise SystemExit("The results CSV is missing required columns.")

    if data.empty:
        raise SystemExit("No network measurements were collected.")

    total_download = int(data["download_bytes"].sum())
    total_upload = int(data["upload_bytes"].sum())

    print("\nNETWORK USAGE SUMMARY")
    print("---------------------")
    print(f"Total downloaded: {total_download:,} bytes")
    print(f"Total uploaded:   {total_upload:,} bytes")
    print(f"Download:         {total_download / 1_000_000:.3f} MB")
    print(f"Upload:           {total_upload / 1_000_000:.3f} MB")
    print(f"Measurements:     {len(data)}")

    # Plot the measured upload and download speeds over time.
    plt.figure(figsize=(11, 5))
    plt.plot(
        data["timestamp"],
        data["download_mbps"],
        label="Download",
    )
    plt.plot(
        data["timestamp"],
        data["upload_mbps"],
        label="Upload",
    )

    plt.title("NetScope - Network Usage")
    plt.xlabel("Time (seconds)")
    plt.ylabel("Speed (Mbps)")
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()