#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <fstream>

using namespace std;

class InputModule {
public:
    vector<string> readLines(const string& filename) {
        vector<string> lines;
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "无法打开文件，使用默认输入（控制台）" << endl;

            string line;
            cout << "请输入句子（输入 END 结束）:" << endl;
            while (true) {
                getline(cin, line);
                if (line == "END") break;
                if (!line.empty()) lines.push_back(line);
            }
            return lines;
        }

        string line;
        while (getline(file, line)) {
            if (!line.empty())
                lines.push_back(line);
        }

        file.close();
        return lines;
    }
};

class CircularShifter {
public:
    vector<string> shift(const vector<string>& lines) {
        vector<string> result;

        for (const string& line : lines) {
            vector<string> words = split(line);

            int n = words.size();
            for (int i = 0; i < n; i++) {
                string shifted = "";

                for (int j = i; j < n; j++) {
                    shifted += words[j] + " ";
                }
                for (int j = 0; j < i; j++) {
                    shifted += words[j] + " ";
                }

                // 去掉末尾空格
                shifted.pop_back();

                result.push_back(shifted);
            }
        }

        return result;
    }

private:
    vector<string> split(const string& line) {
        vector<string> words;
        stringstream ss(line);
        string word;

        while (ss >> word) {
            words.push_back(word);
        }

        return words;
    }
};

class Sorter {
public:
    vector<string> sort(vector<string> data) {
        std::sort(data.begin(), data.end());
        return data;
    }
};

class OutputModule {
public:
    void print(const vector<string>& data) {
        cout << "\n===== KWIC RESULT =====" << endl;
        for (const string& line : data) {
            cout << line << endl;
        }
    }
};

class KWICSystem {
private:
    InputModule input;
    CircularShifter shifter;
    Sorter sorter;
    OutputModule output;

public:
    void run(const string& filename) {
        vector<string> lines = input.readLines(filename);

        vector<string> shifted = shifter.shift(lines);

        vector<string> sorted = sorter.sort(shifted);

        output.print(sorted);
    }
};

int main() {
    KWICSystem system;

    // 方式1：文件输入（推荐）
    // 把 input.txt 放在同目录
    system.run("input.txt");

    return 0;
}