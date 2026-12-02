#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Giao dich doc tu transactions.txt
struct Transaction {
    string id;
    string timestamp;
    string status;
    string message;
};

// Tu khoa doc tu keywords.txt
struct Keyword {
    string word;
    int priority;
};

// Mot dong ket qua cua alerts.txt
struct AlertRow {
    string keyword;
    int priority;
    string transactionId;
    int count;
    vector<int> positions;
};

// Cho phep doi nhanh neu yeu cau khong co dong tieu de
const bool WRITE_HEADER = true;

// Chuyen xau sang chu thuong (chi ASCII nen do dai khong doi)
string toLowerAscii(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] - 'A' + 'a';
    }
    return s;
}

// Bo ky tu xuong dong con sot lai (file tao tren Windows co the co '\r')
void trimLineEnd(string& line) {
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();
}

// Tach dong theo dau '|'; cot cuoi giu nguyen phan con lai
bool splitFields(const string& line, int expected, vector<string>& fields) {
    fields.clear();
    size_t start = 0;
    for (int i = 0; i < expected - 1; i++) {
        size_t pos = line.find('|', start);
        if (pos == string::npos) return false;
        fields.push_back(line.substr(start, pos - start));
        start = pos + 1;
    }
    fields.push_back(line.substr(start));
    return true;
}

bool isNumber(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// Doc transactions.txt: bo dong tieu de, bao loi dong sai dinh dang
bool readTransactions(const string& path, vector<Transaction>& list) {
    ifstream in(path.c_str());
    if (!in.is_open()) {
        cout << "Loi: khong mo duoc file " << path << endl;
        return false;
    }
    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        lineNo++;
        trimLineEnd(line);
        if (lineNo == 1 || line.empty()) continue;
        vector<string> f;
        if (!splitFields(line, 4, f) || f[0].empty() || f[2].empty()) {
            cout << "Loi: dong " << lineNo << " cua " << path << " sai dinh dang, bo qua" << endl;
            continue;
        }
        Transaction t = {f[0], f[1], f[2], f[3]};
        list.push_back(t);
    }
    return true;
}

// Doc keywords.txt
bool readKeywords(const string& path, vector<Keyword>& list) {
    ifstream in(path.c_str());
    if (!in.is_open()) {
        cout << "Loi: khong mo duoc file " << path << endl;
        return false;
    }
    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        lineNo++;
        trimLineEnd(line);
        if (lineNo == 1 || line.empty()) continue;
        vector<string> f;
        if (!splitFields(line, 2, f) || f[0].empty() || !isNumber(f[1])) {
            cout << "Loi: dong " << lineNo << " cua " << path << " sai dinh dang, bo qua" << endl;
            continue;
        }
        Keyword k = {toLowerAscii(f[0]), stoi(f[1])};
        list.push_back(k);
    }
    return true;
}

// Brute Force: tim MOI vi tri xuat hien (ke ca chong lap)
void bruteForceAll(const string& text, const string& pattern,
                   vector<int>& positions, long long& comparisons) {
    positions.clear();
    int n = text.size(), m = pattern.size();
    if (m == 0 || m > n) return;
    for (int s = 0; s <= n - m; s++) {
        int j = 0;
        while (j < m) {
            comparisons++;
            if (text[s + j] != pattern[j]) break;
            j++;
        }
        if (j == m) positions.push_back(s);
    }
}

// Boyer-Moore ban Bad Character 
void boyerMooreAll(const string& text, const string& pattern,
                   vector<int>& positions, long long& comparisons) {
    positions.clear();
    int n = text.size(), m = pattern.size();
    if (m == 0 || m > n) return;

    // Bang last occurrence: vi tri cuoi cung cua moi ky tu trong mau
    int last[256];
    for (int c = 0; c < 256; c++) last[c] = -1;
    for (int i = 0; i < m; i++) last[(unsigned char)pattern[i]] = i;

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        // So sanh tu phai sang trai
        while (j >= 0) {
            comparisons++;
            if (pattern[j] != text[s + j]) break;
            j--;
        }
        if (j < 0) {
            positions.push_back(s);
            s += 1; // khop day du: dich 1 de giu moi vi tri chong lap
        } else {
            int shift = j - last[(unsigned char)text[s + j]];
            s += max(1, shift);
        }
    }
}
//Boyer-Moore ban good suffix
// Quy tac thu tu: priority tang dan, sau do transactionId tang dan
bool isBefore(const AlertRow& a, const AlertRow& b) {
    if (a.priority != b.priority) return a.priority < b.priority;
    return a.transactionId < b.transactionId;
}

// Insertion Sort (on dinh)
void sortResults(vector<AlertRow>& rows) {
    for (size_t i = 1; i < rows.size(); i++) {
        AlertRow key = rows[i];
        int j = (int)i - 1;
        while (j >= 0 && isBefore(key, rows[j])) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = key;
    }
}

string joinPositions(const vector<int>& positions) {
    string result;
    for (size_t i = 0; i < positions.size(); i++) {
        if (i > 0) result += ",";
        result += to_string(positions[i]);
    }
    return result;
}

bool writeResults(const string& path, const vector<AlertRow>& rows) {
    ofstream out(path.c_str());
    if (!out.is_open()) {
        cout << "Loi: khong ghi duoc file " << path << " (da tao thu muc output chua?)" << endl;
        return false;
    }
    if (WRITE_HEADER) out << "keyword|transaction_id|count|positions_0_based\n";
    for (size_t i = 0; i < rows.size(); i++) {
        out << rows[i].keyword << "|" << rows[i].transactionId << "|"
            << rows[i].count << "|" << joinPositions(rows[i].positions) << "\n";
    }
    return true;
}

int main() {
    vector<Transaction> transactions;
    vector<Keyword> keywords;
    if (!readTransactions("data/transactions.txt", transactions)) return 1;
    if (!readKeywords("data/keywords.txt", keywords)) return 1;
    cout << "Da doc " << transactions.size() << " giao dich, "
         << keywords.size() << " tu khoa" << endl;

    vector<AlertRow> rows;
    long long bruteForceComparisons = 0, boyerMooreComparisons = 0;
    bool allMatch = true;

    for (size_t t = 0; t < transactions.size(); t++) {
        if (transactions[t].status != "FAILED") continue; // chi xet FAILED
        string text = toLowerAscii(transactions[t].message);

        for (size_t k = 0; k < keywords.size(); k++) {
            vector<int> posBrute, posBoyer;
            bruteForceAll(text, keywords[k].word, posBrute, bruteForceComparisons);
            boyerMooreAll(text, keywords[k].word, posBoyer, boyerMooreComparisons);

            if (posBrute != posBoyer) {
                allMatch = false;
                cout << "Canh bao: hai thuat toan lech ket qua tai " << transactions[t].id
                     << " voi tu khoa " << keywords[k].word << endl;
            }
            if (!posBrute.empty()) {
                AlertRow row = {keywords[k].word, keywords[k].priority,
                                transactions[t].id, (int)posBrute.size(), posBrute};
                rows.push_back(row);
            }
        }
    }

    sortResults(rows);
    if (!writeResults("output/alerts.txt", rows)) return 1;

    cout << "So dong canh bao: " << rows.size() << endl;
    cout << "Doi chieu Brute Force va Boyer-Moore: " << (allMatch ? "TRUNG KHOP" : "CO LECH") << endl;
    cout << "So phep so sanh ky tu - Brute Force: " << bruteForceComparisons << endl;
    cout << "So phep so sanh ky tu - Boyer-Moore: " << boyerMooreComparisons << endl;
    return 0;
}