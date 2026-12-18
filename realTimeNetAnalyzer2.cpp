// Created by Simeon Branch-Eason
// 12/18/2026
// Network Traffic Analyzer - Version 1
// Reads network activity and records to a CSV file. For another program.
//    # i should add a cariage return maybe


#define _WIN32_WINNT 0x0600
#define WINVER 0x0600

#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <netioapi.h>

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>
using namespace std;// breakes some of the stds
using namespace chrono_literals; //tentative fix

struct TrafficTotals {
    unsigned long long received = 0;
    unsigned long long sent = 0;
};

bool readNetworkTotals(TrafficTotals &totals);

// Add counters from active, non-loopback network interfaces.


int main(int argc, char* argv[]) {
    // this is the time in seconds if you want to change it change this. 
    //aka 60 seconds is 1 minute, 600 is 10, 3600 seconds is 1 hour, 86400 seconds is 24 hours
    int durationSeconds = 60;
    char choice;

   /* cout << "Do You want a custom duration? (y/n): ";    
    cin >> choice;
    if (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N') {
        cerr << "Invalid choice. Please enter 'y' or 'n'.\n";
        main(argc, argv); // Restart the main function for a valid input
    }else if (choice == 'y' || choice == 'Y') {
        cout << "Duration must be between 1 and 86400 seconds.\n";
        cout << "Enter duration in seconds: ";
        cin >> durationSeconds;
    }

    if (argc > 1) {
        try {
            durationSeconds = stoi(argv[1]);
        } catch (...) {
            cerr << "Usage: NetScope.exe [duration_seconds]\n";
            return 1;
        }
    }*/

    do {//check for user input and validates it
        cout << "Do you want a custom duration? (y/n): ";
        cin >> choice;

        if (choice == 'y' || choice == 'Y') {
            cout << "Duration must be between 1 and 86400 seconds.\n";
            cout << "Enter duration in seconds: ";
            do{
                if (!(cin >> durationSeconds)) {
                    cerr << "Invalid duration. Please enter a number.\n";

                    cin.clear();
                    cin.ignore(10000, '\n');
                    durationSeconds = 0;            
                }else if (durationSeconds < 1 || durationSeconds > 86400) {// 1 sec to 1 day
                cerr << "Duration must be between 1 and 86400 seconds.\n";
                }

            }while (durationSeconds < 1 || durationSeconds > 86400);
        }
        else if (choice == 'n' || choice == 'N') {
            durationSeconds = 60;
        }
        else {
            cerr << "Invalid choice. Please enter 'y' or 'n'.\n";
        }

    } while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N');


    try {
        filesystem::create_directories("output");
    } catch (const filesystem::filesystem_error& error) {
        cerr << "Could not create output folder: " << error.what() << '\n';
        return 1;
    }

    const string outputPath = "output/network_usage.csv";
    ofstream output(outputPath);

    if (!output.is_open()) {
        cerr << "Could not create " << outputPath << '\n';
        return 1;
    }

    output << "timestamp,download_bytes,upload_bytes,download_mbps,upload_mbps\n";
    output << fixed << setprecision(3);//this it the percision can be changed to increase percision via decimal places

    TrafficTotals previous;
    if (!readNetworkTotals(previous)) {
        return 1;
    }

    const auto startTime = chrono::steady_clock::now();

    cout << "\n\nNetScope - Live Network Monitor\n";
    cout << "Collecting Windows network statistics for " << durationSeconds << " seconds.\n";
    cout << "Press Ctrl+C to stop early.\n\n";

    for (int sample = 1; sample <= durationSeconds; ++sample) {
        this_thread::sleep_until( startTime + chrono::seconds(sample));

        TrafficTotals current;
        if (!readNetworkTotals(current)) {
            output.close();
            return 1;
        }

        // Avoid unsigned underflow if an interface resets during monitoring.
        const unsigned long long downloadBytes =
            current.received >= previous.received ? current.received - previous.received : 0; //trinary conditional. aka conditional?true:false;

        const unsigned long long uploadBytes = current.sent >= previous.sent ? current.sent - previous.sent : 0;

        const double downloadMbps = (downloadBytes * 8.0) / 1000000.0;
        const double uploadMbps = (uploadBytes * 8.0) / 1000000.0;

        const auto elapsed = chrono::duration_cast<chrono::seconds>(chrono::steady_clock::now() - startTime).count();// timer

        output << elapsed << ',' << downloadBytes << ',' << uploadBytes << ',' << downloadMbps << ',' << uploadMbps << '\n';
        output.flush();

        cout << "Sample " << sample << "/" << durationSeconds << " | Download: " << downloadMbps << " Mbps" << " | Upload: " << uploadMbps << " Mbps\n";

        previous = current;
    }

    output.close();

    cout << "\nCollection complete.\n";
    cout << "Measurements saved to: " << outputPath << '\n';
    return 0;
}

bool readNetworkTotals(TrafficTotals &totals) {
    PMIB_IF_TABLE2 table = nullptr;

    const NETIO_STATUS status = GetIfTable2(&table);
    if (status != NO_ERROR || table == nullptr) {
        cerr << "Error: Windows could not read network-interface statistics. " << "Error code: " << status << '\n';
        return false;
    }

    for (ULONG i = 0; i < table->NumEntries; ++i) {
        const MIB_IF_ROW2& row = table->Table[i];

        if (row.Type == IF_TYPE_SOFTWARE_LOOPBACK ||
            row.OperStatus != IfOperStatusUp) {
            continue;
        }

        totals.received += row.InOctets;
        totals.sent += row.OutOctets;
    }

    FreeMibTable(table);
    return true;
}