

#include <mysql/mysql.h>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <limits>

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
        cout << "Connection failed: " << mysql_error(conn) << endl;
        return nullptr;
    }

    return conn;
}


vector<string> fetch_topics(MYSQL* conn) {
    vector<string> topics;

    if (mysql_query(conn, "SELECT DISTINCT topic FROM questions ORDER BY topic")) {
        cout << mysql_error(conn) << endl;
        return topics;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(res))) {
        topics.push_back(row[0]);
    }

    mysql_free_result(res);
    return topics;
}



vector<string> select_topics(const vector<string>& topics) {

    cout << "\nAvailable Topics:\n";
    for (int i = 0; i < topics.size(); i++) {
        cout << i + 1 << ". " << topics[i] << endl;
    }

    int n;
    cout << "\nHow many topics do you want to select? ";
    cin >> n;

    vector<string> chosen;

    cout << "Enter " << n << " topic indices:\n";

    for (int i = 0; i < n; i++) {
        int idx;
        cin >> idx;

        if (idx >= 1 && idx <= topics.size()) {
            chosen.push_back(topics[idx - 1]);
        } else {
            cout << "Invalid index ignored\n";
        }
    }

    return chosen;
}



vector<Row> fetch_questions(MYSQL* conn, const vector<string>& topics) {
    vector<Row> rows;

    if (topics.empty()) return rows;

    string query = "SELECT id, question_text, topic, difficulty, marks FROM questions WHERE topic IN (";

    for (int i = 0; i < topics.size(); i++) {
        query += "'" + topics[i] + "'";
        if (i != topics.size() - 1) query += ",";
    }

    query += ")";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return rows;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(res))) {
        Row q;

        q.id = atol(row[0]);
        q.text = row[1];
        q.topic = row[2];
        q.difficulty = row[3];
        q.marks = atoi(row[4]);

        rows.push_back(q);
    }

    mysql_free_result(res);
    return rows;
}



vector<Question> group_questions(const vector<Row>& rows) {
    map<string, Question> mp;

    for (auto &r : rows) {
        auto &q = mp[r.text];

        q.id = r.id;
        q.text = r.text;
        q.marks = r.marks;
        q.difficulty = r.difficulty;
        q.topics.insert(r.topic);
    }

    vector<Question> result;

    for (auto &p : mp) {
        result.push_back(p.second);
    }

    return result;
}



vector<Question> greedy_select(vector<Question>& questions,
                               const vector<string>& requiredTopics) {

    set<string> required(requiredTopics.begin(), requiredTopics.end());
    set<string> covered;

    vector<Question> selected;

    while (covered.size() < required.size()) {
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
    }
    if (covered.size() < required.size()) {
    cout << "\n⚠️ Warning: Could not cover all selected topics.\n";

    cout << "Missing topics: ";
    for (auto &t : required) {
        if (!covered.count(t)) cout << t << " ";
    }
    cout << endl;
}

    return selected;
}



int main() {

    MYSQL* conn = db_connect();
    if (!conn) return 1;

    auto topics = fetch_topics(conn);

    if (topics.empty()) {
        cout << "No topics found.\n";
        return 0;
    }

    auto chosen = select_topics(topics);

    if (chosen.empty()) {
        cout << "No topics selected.\n";
        return 0;
    }

    cout << "\nSelected Topics:\n";
    for (auto &t : chosen) cout << t << endl;

    auto rows = fetch_questions(conn, chosen);

    if (rows.empty()) {
        cout << "No questions found.\n";
        return 0;
    }

    auto grouped = group_questions(rows);

    auto selected = greedy_select(grouped, chosen);

    cout << "\nSelected Questions:\n";

    for (auto &q : selected) {
        cout << "\n[" << q.id << "] (" << q.marks << " marks)\n";
        cout << "Topics: ";
        for (auto &t : q.topics) cout << t << " ";
        cout << "\nQ: " << q.text << endl;
    }

    mysql_close(conn);

    return 0;
}