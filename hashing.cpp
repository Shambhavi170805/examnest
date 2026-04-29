

#include <mysql.h>
#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <cctype>

using namespace std;



struct Row {
    long id;
    string text;
    string topic;
    string difficulty;
    int marks;
};

struct Question {
    long id;
    string text;
    set<string> topics;
    string difficulty;
    int marks;
};

struct FetchRequest {
    vector<string> topics;
    vector<string> difficulties;
};



MYSQL* db_connect() {
    MYSQL* conn = mysql_init(nullptr);

    if (!mysql_real_connect(conn, "127.0.0.1", "examuser", "ExamPass!23",
                            "examnest", 3306, nullptr, 0)) {
        cout << "DB Connection Failed: " << mysql_error(conn) << endl;
        return nullptr;
    }
    return conn;
}



string normalize_text(const string& s) {
    string out;
    for (char ch : s) {
        if (isalnum(ch)) out += tolower(ch);
        else if (isspace(ch)) out += ' ';
    }
    return out;
}



vector<string> input_topics(const vector<string>& all) {
    cout << "\nAvailable Topics:\n";
    for (int i = 0; i < all.size(); i++) {
        cout << i + 1 << ". " << all[i] << endl;
    }

    int n;
    cout << "\nHow many topics do you want? ";
    cin >> n;

    if (n <= 0 || n > all.size()) {
        cout << "Invalid number. Defaulting to 1.\n";
        n = 1;
    }

    cout << "Enter " << n << " topic indices: ";

    vector<string> res;
    set<int> used;

    for (int i = 0; i < n; i++) {
        int idx;
        cin >> idx;

        if (idx >= 1 && idx <= all.size() && !used.count(idx)) {
            res.push_back(all[idx - 1]);
            used.insert(idx);
        } else {
            cout << "⚠ Invalid/duplicate ignored\n";
        }
    }

    return res;
}



vector<string> input_difficulty() {
    cout << "\nSelect difficulty:\n";
    cout << "1 -> easy\n2 -> medium\n3 -> hard\n4 -> all\n";

    int choice;
    cin >> choice;

    vector<string> res;

    if (choice == 1) res.push_back("easy");
    else if (choice == 2) res.push_back("medium");
    else if (choice == 3) res.push_back("hard");
    else if (choice == 4) {
        res = {"easy", "medium", "hard"};
    } else {
        cout << "Invalid choice. Defaulting to all.\n";
        res = {"easy", "medium", "hard"};
    }

    return res;
}



vector<Row> fetch_questions(MYSQL* conn, const FetchRequest& req) {
    vector<Row> rows;

    if (req.topics.empty()) return rows;

    string query = "SELECT id, question_text, topic, difficulty, marks FROM questions WHERE topic IN (";

    for (int i = 0; i < req.topics.size(); i++) {
        query += "'" + req.topics[i] + "'";
        if (i != req.topics.size() - 1) query += ",";
    }
    query += ")";

    if (!req.difficulties.empty()) {
        query += " AND LOWER(difficulty) IN (";
        for (int i = 0; i < req.difficulties.size(); i++) {
            query += "'" + req.difficulties[i] + "'";
            if (i != req.difficulties.size() - 1) query += ",";
        }
        query += ")";
    }

    cout << "\nQUERY: " << query << endl;

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return rows;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(res))) {
        rows.push_back({
            row[0] ? atol(row[0]) : 0,
            row[1] ? row[1] : "",
            row[2] ? row[2] : "",
            row[3] ? row[3] : "",
            row[4] ? atoi(row[4]) : 0
        });
    }

    mysql_free_result(res);

    cout << "Rows fetched: " << rows.size() << endl;

    return rows;
}



vector<Question> group_questions(const vector<Row>& rows) {
    unordered_map<string, Question> mp;

    for (auto &r : rows) {
        string key = normalize_text(r.text) + "_" + to_string(r.marks);

        if (mp.find(key) == mp.end()) {
            Question q;
            q.id = r.id;
            q.text = r.text;
            q.marks = r.marks;
            q.difficulty = r.difficulty;
            q.topics.insert(r.topic);
            mp[key] = q;
        } else {
            mp[key].topics.insert(r.topic);
        }
    }

    vector<Question> result;
    for (auto &p : mp) result.push_back(p.second);

    return result;
}



vector<Question> greedy_select(vector<Question> questions,
                               const vector<string>& requiredTopics) {

    set<string> required(requiredTopics.begin(), requiredTopics.end());
    set<string> covered;
    vector<Question> selected;

    while (covered.size() < required.size() && !questions.empty()) {
        int bestIndex = -1;
        int maxCover = 0;

        for (int i = 0; i < questions.size(); i++) {
            int count = 0;

            for (auto &t : questions[i].topics) {
                if (required.count(t) && !covered.count(t)) {
                    count++;
                }
            }

            if (count > maxCover) {
                maxCover = count;
                bestIndex = i;
            }
        }

        if (bestIndex == -1) break;

        selected.push_back(questions[bestIndex]);

        for (auto &t : questions[bestIndex].topics) {
            covered.insert(t);
        }

        questions.erase(questions.begin() + bestIndex);
    }

    
    if (selected.empty() && !questions.empty()) {
        cout << "\nFallback activated\n";
        for (int i = 0; i < min(5, (int)questions.size()); i++) {
            selected.push_back(questions[i]);
        }
    }

    return selected;
}



void print_questions(const vector<Question>& qs) {
    if (qs.empty()) {
        cout << "\nNo questions generated.\n";
        return;
    }

    for (auto &q : qs) {
        cout << "\n[" << q.id << "] (" << q.marks << " marks, " << q.difficulty << ")\n";
        cout << "Topics: ";
        for (auto &t : q.topics) cout << t << " ";
        cout << "\nQ: " << q.text << endl;
    }
}



int main() {
    MYSQL* conn = db_connect();
    if (!conn) return 1;

    vector<string> topics;

    mysql_query(conn, "SELECT DISTINCT topic FROM questions");
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(res))) {
        topics.push_back(row[0]);
    }
    mysql_free_result(res);

    auto chosen = input_topics(topics);
    auto diffs = input_difficulty();

    FetchRequest req;
    req.topics = chosen;
    req.difficulties = diffs;

    auto rows = fetch_questions(conn, req);

    if (rows.empty()) {
        cout << "\nNo questions found.\n";
        return 0;
    }

    auto uniqueQuestions = group_questions(rows);

    if (uniqueQuestions.empty()) {
        cout << "\nNo unique questions.\n";
        return 0;
    }

    auto finalQs = greedy_select(uniqueQuestions, chosen);

    print_questions(finalQs);

    mysql_close(conn);
    return 0;
}