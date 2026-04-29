// knapsack_db.cpp
// Compile:
// g++ -std=c++17 knapsack_db.cpp -o knapsack $(mysql_config --cflags --libs)

#include <mysql.h>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <set>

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

string getenv_or(const char* name, const char* def) {
    const char* v = getenv(name);
    return v ? string(v) : string(def);
}

MYSQL* db_connect() {
    string host = getenv_or("DB_HOST", "127.0.0.1");
    unsigned int port = stoi(getenv_or("DB_PORT", "3306"));
    string user = getenv_or("DB_USER", "examuser");
    string pass = getenv_or("DB_PASS", "ExamPass!23");
    string dbname = getenv_or("DB_NAME", "examnest");
    

    MYSQL* conn = mysql_init(nullptr);
    if (!mysql_real_connect(conn, host.c_str(), user.c_str(),
                            pass.c_str(), dbname.c_str(), port, nullptr, 0)) {
        cout << "Connection failed: " << mysql_error(conn) << "\n";
        mysql_close(conn);
        return nullptr;
    }
    return conn;
}

vector<string> fetch_topics(MYSQL* conn) {
    vector<string> topics;
    if (mysql_query(conn, "SELECT DISTINCT topic FROM questions ORDER BY topic")) {
        cout << "SQL error: " << mysql_error(conn) << "\n";
        return topics;
    }
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res))) {
        if (row[0]) topics.emplace_back(row[0]);
    }
    mysql_free_result(res);
    return topics;
}

vector<string> select_topics(const vector<string>& topics) {
    if (topics.empty()) return {};
    cout << "\nAvailable Topics:\n";
    for (int i = 0; i < (int)topics.size(); i++) {
        cout << "  " << i + 1 << ". " << topics[i] << "\n";
    }

    int n;
    cout << "\nHow many topics do you want to select? ";
    if (!(cin >> n) || n <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return {};
    }
    n = min(n, (int)topics.size());

    cout << "Enter topic indices (space-separated):\n";
    vector<string> chosen;
    set<int> seen;
    for (int i = 0; i < n; i++) {
        int idx;
        cin >> idx;
        if (idx >= 1 && idx <= (int)topics.size() && !seen.count(idx)) {
            chosen.push_back(topics[idx - 1]);
            seen.insert(idx);
        }
    }
    return chosen;
}

vector<Row> fetch_questions(MYSQL* conn, const vector<string>& topics) {
    vector<Row> rows;
    if (topics.empty()) return rows;

    ostringstream q;
    q << "SELECT id, question_text, topic, difficulty, marks FROM questions WHERE topic IN (";
    for (int i = 0; i < (int)topics.size(); i++) {
        q << "'" << topics[i] << "'";
        if (i + 1 < (int)topics.size()) q << ",";
    }
    q << ")";

    if (mysql_query(conn, q.str().c_str())) {
        cout << "SQL error: " << mysql_error(conn) << "\n";
        return rows;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res))) {
        if (!row[0] || !row[1] || !row[2] || !row[3] || !row[4]) continue;
        rows.push_back({
            atol(row[0]),
            string(row[1]),
            string(row[2]),
            string(row[3]),
            atoi(row[4])
        });
    }
    mysql_free_result(res);
    return rows;
}

vector<Question> group_questions(const vector<Row>& rows) {
    map<string, Question> mp;
    for (auto const &r : rows) {
        auto &q = mp[r.text];
        q.id = r.id;
        q.text = r.text;
        q.marks = r.marks;
        q.difficulty = r.difficulty;
        q.topics.insert(r.topic);
    }
    vector<Question> result;
    result.reserve(mp.size());
    for (auto &p : mp) {
        result.push_back(p.second);
    }
    return result;
}

vector<Question> knapsack_select(const vector<Question>& questions, int targetMarks) {
    if (targetMarks <= 0 || questions.empty()) return {};

    int n = questions.size();
    vector<vector<int>> dp(n + 1, vector<int>(targetMarks + 1, 0));

    for (int i = 1; i <= n; i++) {
        int wt = questions[i - 1].marks;
        for (int w = 0; w <= targetMarks; w++) {
            if (wt <= w)
                dp[i][w] = max(dp[i - 1][w], dp[i - 1][w - wt] + wt);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    vector<Question> selected;
    int w = targetMarks;
    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            selected.push_back(questions[i - 1]);
            w -= questions[i - 1].marks;
        }
    }
    reverse(selected.begin(), selected.end());
    return selected;
}

int main() {
    cout << "\n===== QUESTION PAPER GENERATOR (KNAPSACK) =====\n";

    MYSQL* conn = db_connect();
    if (!conn) return 1;

    auto topics = fetch_topics(conn);
    if (topics.empty()) {
        cout << "No topics found.\n";
        mysql_close(conn);
        return 0;
    }

    auto chosenTopics = select_topics(topics);
    if (chosenTopics.empty()) {
        cout << "No topics selected.\n";
        mysql_close(conn);
        return 0;
    }

    auto rows = fetch_questions(conn, chosenTopics);
    if (rows.empty()) {
        cout << "No questions found for selected topics.\n";
        mysql_close(conn);
        return 0;
    }

    auto grouped = group_questions(rows);

    int target;
    cout << "\nEnter total marks: ";
    if (!(cin >> target) || target <= 0) {
        cout << "Invalid target marks.\n";
        mysql_close(conn);
        return 0;
    }

    auto selected = knapsack_select(grouped, target);
    int total = 0;
    cout << "\nSelected Questions:\n";
    for (auto const &q : selected) {
        cout << "\n[" << q.id << "] (" << q.marks << " marks)\n";
        cout << "Topics: ";
        for (auto const &t : q.topics) cout << t << " ";
        cout << "\nQ: " << q.text << "\n";
        total += q.marks;
    }
    cout << "\nTotal marks selected: " << total << "\n";

    mysql_close(conn);
    return 0;
}