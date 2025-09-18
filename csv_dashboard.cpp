#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <limits>
#include <math.h>
using namespace std;
class CSVProcessor {
private:
    vector<vector<string>> data;
    vector<string> headers;
    string filename;

public:
    CSVProcessor(const string& file) : filename(file) {}

    bool loadCSV() {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Error: Cannot open file " << filename << endl;
            return false;
        }

        string line;
        bool firstLine = true;
        
        while (getline(file, line)) {
            vector<string> row = parseLine(line);
            
            if (firstLine) {
                headers = row;
                firstLine = false;
            } else {
                data.push_back(row);
            }
        }
        
        file.close();
        cout << "Successfully loaded " << data.size() << " records from " << filename << endl;
        return true;
    }

    vector<string> parseLine(const string& line) {
        vector<string> result;
        stringstream ss;
        bool inQuotes = false;
        
        for (size_t i = 0; i < line.length(); i++) {
            char c = line[i];
            
            if (c == '"') {
                inQuotes = !inQuotes;
            } else if (c == ',' && !inQuotes) {
                result.push_back(trim(ss.str()));
                ss.str("");
                ss.clear();
            } else {
                ss << c;
            }
        }
        result.push_back(trim(ss.str()));
        return result;
    }

    string trim(const string& str) {
        size_t first = str.find_first_not_of(' ');
        if (first == string::npos) return "";
        size_t last = str.find_last_not_of(' ');
        return str.substr(first, (last - first + 1));
    }

    void displayInfo() {
        cout << "\n=== DATASET INFORMATION ===" << endl;
        cout << "File: " << filename << endl;
        cout << "Rows: " << data.size() << endl;
        cout << "Columns: " << headers.size() << endl;
        
        cout << "\nColumn Names:" << endl;
        for (size_t i = 0; i < headers.size(); i++) {
            cout << i + 1 << ". " << headers[i] << endl;
        }
    }

    void displaySample(int rows = 5) {
        cout << "\n=== SAMPLE DATA ===" << endl;
        
        for (size_t i = 0; i < headers.size(); i++) {
            cout << setw(15) << headers[i];
        }
        cout << endl;
        cout << string(headers.size() * 15, '-') << endl;
        
        int displayRows = min(rows, static_cast<int>(data.size()));
        for (int i = 0; i < displayRows; i++) {
            for (size_t j = 0; j < data[i].size() && j < headers.size(); j++) {
                cout << setw(15) << data[i][j];
            }
            cout << endl;
        }
    }

    int getColumnIndex(const string& columnName) {
        for (size_t i = 0; i < headers.size(); i++) {
            if (headers[i] == columnName) {
                return i;
            }
        }
        return -1;
    }

    bool isNumeric(const string& str) {
        if (str.empty()) return false;
        istringstream iss(str);
        double d;
        return (iss >> d) && iss.eof();
    }

    double toDouble(const string& str) {
        try {
            return stod(str);
        } catch (...) {
            return 0.0;
        }
    }

    void calculateStatistics(const string& columnName) {
        int colIndex = getColumnIndex(columnName);
        if (colIndex == -1) {
            cout << "Column '" << columnName << "' not found!" << endl;
            return;
        }

        vector<double> values;
        for (const auto& row : data) {
            if (colIndex < row.size() && isNumeric(row[colIndex])) {
                values.push_back(toDouble(row[colIndex]));
            }
        }

        if (values.empty()) {
            cout << "No numeric values found in column '" << columnName << "'" << endl;
            return;
        }

        sort(values.begin(), values.end());

        double sum = accumulate(values.begin(), values.end(), 0.0);
        double mean = sum / values.size();
        double min = values.front();
        double max = values.back();
        double median = (values.size() % 2 == 0) ? 
            (values[values.size()/2 - 1] + values[values.size()/2]) / 2.0 : 
            values[values.size()/2];

        double variance = 0.0;
        for (double val : values) {
            variance += (val - mean) * (val - mean);
        }
        variance /= values.size();
        double stddev = sqrt(variance);

        cout << "\n=== STATISTICS FOR '" << columnName << "' ===" << endl;
        cout << fixed << setprecision(2);
        cout << "Count: " << values.size() << endl;
        cout << "Mean: " << mean << endl;
        cout << "Median: " << median << endl;
        cout << "Min: " << min << endl;
        cout << "Max: " << max << endl;
        cout << "Std Dev: " << stddev << endl;
        cout << "Sum: " << sum << endl;
    }

    void groupBy(const string& groupColumn, const string& valueColumn, const string& operation) {
        int groupColIndex = getColumnIndex(groupColumn);
        int valueColIndex = getColumnIndex(valueColumn);

        if (groupColIndex == -1 || valueColIndex == -1) {
            cout << "One or both columns not found!" << endl;
            return;
        }

        map<string, vector<double>> groups;

        for (const auto& row : data) {
            if (groupColIndex < row.size() && valueColIndex < row.size()) {
                string groupKey = row[groupColIndex];
                if (isNumeric(row[valueColIndex])) {
                    groups[groupKey].push_back(toDouble(row[valueColIndex]));
                }
            }
        }

        cout << "\n=== GROUP BY '" << groupColumn << "' - " << operation << " of '" << valueColumn << "' ===" << endl;
        cout << setw(20) << groupColumn << setw(15) << operation << endl;
        cout << string(35, '-') << endl;

        for (const auto& group : groups) {
            double result = 0.0;
            if (operation == "sum") {
                result = accumulate(group.second.begin(), group.second.end(), 0.0);
            } else if (operation == "avg" || operation == "average") {
                result = accumulate(group.second.begin(), group.second.end(), 0.0) / group.second.size();
            } else if (operation == "count") {
                result = group.second.size();
            } else if (operation == "min") {
                result = *min_element(group.second.begin(), group.second.end());
            } else if (operation == "max") {
                result = *max_element(group.second.begin(), group.second.end());
            }

            cout << setw(20) << group.first << setw(15) << fixed << setprecision(2) << result << endl;
        }
    }

    void filterData(const string& columnName, const string& condition, const string& value) {
        int colIndex = getColumnIndex(columnName);
        if (colIndex == -1) {
            cout << "Column '" << columnName << "' not found!" << endl;
            return;
        }

        vector<vector<string>> filteredData;
        
        for (const auto& row : data) {
            if (colIndex < row.size()) {
                bool matches = false;
                
                if (condition == "equals" || condition == "=") {
                    matches = (row[colIndex] == value);
                } else if (condition == "contains") {
                    matches = (row[colIndex].find(value) != string::npos);
                } else if (condition == ">" && isNumeric(row[colIndex]) && isNumeric(value)) {
                    matches = (toDouble(row[colIndex]) > toDouble(value));
                } else if (condition == "<" && isNumeric(row[colIndex]) && isNumeric(value)) {
                    matches = (toDouble(row[colIndex]) < toDouble(value));
                } else if (condition == ">=" && isNumeric(row[colIndex]) && isNumeric(value)) {
                    matches = (toDouble(row[colIndex]) >= toDouble(value));
                } else if (condition == "<=" && isNumeric(row[colIndex]) && isNumeric(value)) {
                    matches = (toDouble(row[colIndex]) <= toDouble(value));
                }
                
                if (matches) {
                    filteredData.push_back(row);
                }
            }
        }

        cout << "\n=== FILTERED DATA: " << columnName << " " << condition << " " << value << " ===" << endl;
        cout << "Found " << filteredData.size() << " matching records" << endl;
        
        if (!filteredData.empty()) {
            for (const auto& header : headers) {
                cout << setw(15) << header;
            }
            cout << endl;
            cout << string(headers.size() * 15, '-') << endl;
            
            int displayRows = min(10, static_cast<int>(filteredData.size()));
            for (int i = 0; i < displayRows; i++) {
                for (size_t j = 0; j < filteredData[i].size() && j < headers.size(); j++) {
                    cout << setw(15) << filteredData[i][j];
                }
                cout << endl;
            }
            
            if (filteredData.size() > 10) {
                cout << "... and " << (filteredData.size() - 10) << " more rows" << endl;
            }
        }
    }

    void valueFrequency(const string& columnName) {
        int colIndex = getColumnIndex(columnName);
        if (colIndex == -1) {
            cout << "Column '" << columnName << "' not found!" << endl;
            return;
        }

        map<string, int> frequency;
        for (const auto& row : data) {
            if (colIndex < row.size()) {
                frequency[row[colIndex]]++;
            }
        }

        vector<pair<string, int>> freqPairs(frequency.begin(), frequency.end());
        sort(freqPairs.begin(), freqPairs.end(), 
                  [](const pair<string, int>& a, const pair<string, int>& b) {
                      return a.second > b.second;
                  });

        cout << "\n=== VALUE FREQUENCY FOR '" << columnName << "' ===" << endl;
        cout << setw(25) << "Value" << setw(10) << "Count" << setw(10) << "%" << endl;
        cout << string(45, '-') << endl;

        int total = data.size();
        for (const auto& pair : freqPairs) {
            double percentage = (static_cast<double>(pair.second) / total) * 100.0;
            cout << setw(25) << pair.first 
                     << setw(10) << pair.second 
                     << setw(9) << fixed << setprecision(1) << percentage << "%" << endl;
        }
    }

    void exportData(const vector<vector<string>>& exportData, const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Cannot create output file " << filename << endl;
            return;
        }

        for (size_t i = 0; i < headers.size(); i++) {
            file << headers[i];
            if (i < headers.size() - 1) file << ",";
        }
        file << endl;

        for (const auto& row : exportData) {
            for (size_t i = 0; i < row.size(); i++) {
                file << row[i];
                if (i < row.size() - 1) file << ",";
            }
            file << endl;
        }

        file.close();
        cout << "Data exported to " << filename << endl;
    }
};

void displayMenu() {
    cout << "\n=== DATA PROCESSING DASHBOARD ===" << endl;
    cout << "1. Load CSV file" << endl;
    cout << "2. Display dataset info" << endl;
    cout << "3. Show sample data" << endl;
    cout << "4. Calculate statistics" << endl;
    cout << "5. Group by and aggregate" << endl;
    cout << "6. Filter data" << endl;
    cout << "7. Value frequency analysis" << endl;
    cout << "8. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    CSVProcessor* processor = nullptr;
    int choice;

    cout << "Welcome to Data Processing Dashboard!" << endl;

    while (true) {
        displayMenu();
        cin >> choice;
        cin.ignore(); 

        switch (choice) {
            case 1: {
                string filename;
                cout << "Enter CSV filename: ";
                getline(cin, filename);
                
                if (processor) delete processor;
                processor = new CSVProcessor(filename);
                
                if (!processor->loadCSV()) {
                    delete processor;
                    processor = nullptr;
                }
                break;
            }
            case 2: {
                if (!processor) {
                    cout << "Please load a CSV file first!" << endl;
                    break;
                }
                processor->displayInfo();
                break;
            }
            case 3: {
                if (!processor) {
                    cout << "Please load a CSV file first!" << endl;
                    break;
                }
                int rows;
                cout << "Number of rows to display (default 5): ";
                cin >> rows;
                cin.ignore();
                processor->displaySample(rows);
                break;
            }
            case 4: {
                if (!processor) {
                    cout << "Please load a CSV file first!" << endl;
                    break;
                }
                string column;
                cout << "Enter column name for statistics: ";
                getline(cin, column);
                processor->calculateStatistics(column);
                break;
            }
            case 5: {
                if (!processor) {
                    cout << "Please load a CSV file first!" << endl;
                    break;
                }
                string groupCol, valueCol, operation;
                cout << "Enter group column name: ";
                getline(cin, groupCol);
                cout << "Enter value column name: ";
                getline(cin, valueCol);
                cout << "Enter operation (sum/avg/count/min/max): ";
                getline(cin, operation);
                processor->groupBy(groupCol, valueCol, operation);
                break;
            }
            case 6: {
                if (!processor) {
                    cout << "Please load a CSV file first!" << endl;
                    break;
                }
                string column, condition, value;
                cout << "Enter column name: ";
                getline(cin, column);
                cout << "Enter condition (equals/contains/>/</>=/<=/=): ";
                getline(cin, condition);
                cout << "Enter value: ";
                getline(cin, value);
                processor->filterData(column, condition, value);
                break;
            }
            case 7: {
                if (!processor) {
                    cout << "Please load a CSV file first!" << endl;
                    break;
                }
                string column;
                cout << "Enter column name for frequency analysis: ";
                getline(cin, column);
                processor->valueFrequency(column);
                break;
            }
            case 8: {
                cout << "Thank you for using Data Processing Dashboard!" << endl;
                if (processor) delete processor;
                return 0;
            }
            default: {
                cout << "Invalid choice! Please try again." << endl;
                break;
            }
        }
    }

    return 0;
}