#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <string>

using namespace std;


struct StockRow {
    string date;
    double open, high, low, close, adjClose;
    long volume;
};


vector<StockRow> read_csv(const string& filename) {
    vector<StockRow> data;
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return data;
    }

    string line;
    getline(file, line);

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        StockRow row;
        string temp;

        getline(ss, row.date, ',');
        getline(ss, temp, ','); row.open = stod(temp);
        getline(ss, temp, ','); row.high = stod(temp);
        getline(ss, temp, ','); row.low = stod(temp);
        getline(ss, temp, ','); row.close = stod(temp);
        getline(ss, temp, ','); row.adjClose = stod(temp);
        getline(ss, temp, ','); row.volume = stol(temp);

        data.push_back(row);
    }
    return data;
}


vector<double> compute_sma(const vector<double>& series, int window) {
    vector<double> sma(series.size(), NAN);
    double sum = 0;

    for (int i = 0; i < series.size(); i++) {
        sum += series[i];
        if (i >= window) sum -= series[i - window];
        if (i >= window - 1) sma[i] = sum / window;
    }
    return sma;
}

vector<double> compute_ema(const vector<double>& series, int window) {
    vector<double> ema(series.size(), NAN);
    double alpha = 2.0 / (window + 1);
    ema[window - 1] = series[window - 1]; // seed

    for (int i = window; i < series.size(); i++) {
        ema[i] = alpha * series[i] + (1 - alpha) * ema[i - 1];
    }
    return ema;
}


int main() {

    string inputFile;
    cout << "Enter CSV filename (example: AAPL.csv): ";
    cin >> inputFile;

    cout << "Reading data..." << endl;
    vector<StockRow> data = read_csv(inputFile);

    if (data.empty()) {
        cout << "No data found. Exiting." << endl;
        return 0;
    }

    vector<double> closes;
    for (auto& row : data) closes.push_back(row.close);

    int smaWindow = 10;
    int emaWindow = 20;

    cout << "Computing SMA and EMA..." << endl;
    vector<double> sma = compute_sma(closes, smaWindow);
    vector<double> ema = compute_ema(closes, emaWindow);

    cout << "\nLast 5 SMA values:\n";
    for (int i = sma.size() - 5; i < sma.size(); i++)
        cout << sma[i] << endl;

    cout << "\nLast 5 EMA values:\n";
    for (int i = ema.size() - 5; i < ema.size(); i++)
        cout << ema[i] << endl;

    return 0;
}
