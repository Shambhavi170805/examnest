# 📚 ExamNest - Online Examination System

**ExamNest** is a comprehensive online examination platform designed for students to practice and test their knowledge across multiple subjects and algorithms. It features intelligent question paper generation using advanced algorithms like **Knapsack**, **Greedy**, and **Hashing** to create customized exams based on selected topics and difficulty levels.

---

## 🎯 Features

### 🏠 Dashboard & Navigation
- **Student Authentication** - Secure login with Student ID, Course, and Branch selection
- **Subject-Based Exams** - Access various subjects including Data Structures, Database Management, Web Development, and more
- **Algorithm Practice** - Dedicated sections for practicing:
  - **Knapsack Algorithm** - Optimize question selection for target marks
  - **Greedy Algorithm** - Efficiently cover selected topics
  - **Hashing** - Hash-based question grouping and retrieval

### ✍️ Question Paper Generation Wizard
- **Step 1: Topic Selection** - Choose specific topics with multi-select capability
- **Step 2: Total Marks** - Define desired exam marks (5-200)
- **Step 3: Difficulty Level** - Select from Easy, Medium, Hard, or Mixed difficulty
- Automatic paper generation based on algorithm selection

### 📝 Examination Features
- **Question Navigator** - Jump between questions using numbered buttons
- **Question Notes** - Write and save notes for each question
- **Real-time Timer** - Visual and audio warnings for time management
- **Auto-save** - Automatic saving of answers and notes
- **Multiple Question Types** - Multiple choice questions with instant feedback
- **Progress Tracking** - Real-time display of answered/unanswered questions

### 📊 Results & Analytics
- **Instant Results** - Immediate score calculation after exam completion
- **Performance Breakdown** - Topic-wise and difficulty-wise analysis
- **Time Analysis** - Track time spent on each question
- **Answer Review** - Review correct/incorrect answers with explanations

---

## 🛠️ Technology Stack

### Frontend
- **HTML5** - Semantic markup for responsive design
- **CSS3** - Modern styling with gradients and animations
- **JavaScript (Vanilla)** - Client-side interactivity and state management
- **Local Storage** - Client-side data persistence

### Backend
- **Flask 2.3.3** - Python web framework
- **Flask-CORS 4.0.0** - Cross-Origin Resource Sharing support

### Database
- **MySQL 8.0** - Relational database management
- **MySQL Connector Python** - Database connectivity

### Algorithms (C++)
- **Knapsack Algorithm** - 0/1 Knapsack DP for optimal question selection
- **Greedy Algorithm** - Topic coverage optimization
- **Hashing** - Hash-based question deduplication and retrieval

---

## 📂 Project Structure

```
examnest/
├── index.html              # Login/Authentication page
├── dashboard.html          # Main dashboard with subject & algorithm cards
├── test.html              # Examination interface
├── paper.html             # Question paper display
├── questions.html         # Question management interface
├── result.html            # Results and analytics display
├── database.sql           # Database schema and sample questions
├── examnest.db            # SQLite database (optional)
├── mysql_connect.py       # Database connection setup script
├── requirements.txt       # Python dependencies
├── knapsack.cpp          # Knapsack algorithm implementation
├── greedy.cpp            # Greedy algorithm implementation
├── hashing.cpp           # Hashing algorithm implementation
└── server.log            # Application logs
```

---

## 🚀 Installation & Setup

### Prerequisites
- **MySQL Server** (8.0 or higher)
- **Python** (3.8 or higher)
- **C++ Compiler** (for algorithm compilation)
- **Node.js** (optional, for server)

### Step 1: Clone the Repository
```bash
git clone https://github.com/Shambhavi170805/examnest.git
cd examnest
```

### Step 2: Setup Database
```bash
# Connect to MySQL
mysql -u root -p

# Run database setup
source database.sql;
```

Or use the Python setup script:
```bash
python mysql_connect.py
```

### Step 3: Install Dependencies
```bash
pip install -r requirements.txt
```

### Step 4: Configure Database Credentials
Update the connection details in:
- `mysql_connect.py` - Database connection script
- `greedy.cpp` - Greedy algorithm backend
- `hashing.cpp` - Hashing algorithm backend
- `knapsack.cpp` - Knapsack algorithm backend

Default credentials:
```
Host: 127.0.0.1
Port: 3306
User: examuser
Password: ExamPass!23
Database: examnest
```

### Step 5: Compile C++ Algorithms
```bash
# Compile Knapsack
g++ -std=c++17 knapsack.cpp -o knapsack $(mysql_config --cflags --libs)

# Compile Greedy
g++ -std=c++17 greedy.cpp -o greedy $(mysql_config --cflags --libs)

# Compile Hashing
g++ -std=c++17 hashing.cpp -o hashing $(mysql_config --cflags --libs)
```

### Step 6: Start the Application
```bash
# Start Flask server
python app.py

# Application will be available at: http://localhost:9000
```

---

## 📖 Usage Guide

### For Students

#### 1. **Login**
- Enter your Student ID (e.g., CS001)
- Select your Course (B.Tech, BCA, BCS)
- Select your Branch (CSE, ECE, ME, General)
- Click Login

#### 2. **Dashboard Navigation**
- Browse available subjects and algorithms
- Click "Start Test" or "Start Practice" on any card

#### 3. **Configure Your Exam** (Using Wizard)
- **Step 1**: Select topics you want to focus on
- **Step 2**: Enter total marks (system will generate questions to match)
- **Step 3**: Choose difficulty level
- **Step 4**: Click "Start Test"

#### 4. **Taking the Exam**
- Read questions and select answers
- Use question navigator to jump between questions
- Add notes for tricky questions
- Monitor timer and time remaining
- Auto-save keeps your progress safe

#### 5. **Submit & View Results**
- Submit exam when complete or time runs out
- View instant score and breakdown
- Review answers and explanations

---

## 📊 Database Schema

### Questions Table
```sql
CREATE TABLE questions (
  id INT AUTO_INCREMENT PRIMARY KEY,
  question_text VARCHAR(1000) NOT NULL,
  subject VARCHAR(255) NOT NULL,
  topic VARCHAR(100) NOT NULL,
  difficulty ENUM('easy','medium','hard') NOT NULL,
  marks INT NOT NULL,
  option_a VARCHAR(500),
  option_b VARCHAR(500),
  option_c VARCHAR(500),
  option_d VARCHAR(500),
  correct_answer ENUM('A','B','C','D')
);
```

**Sample Data**: 85+ pre-loaded questions covering:
- Data Structures and Algorithms
- Knapsack Algorithms
- Greedy Algorithms
- Hashing Techniques

---

## 🧮 Algorithms Explained

### 1. **Knapsack Algorithm (0/1 Knapsack)**
- **Purpose**: Select questions to reach target marks exactly (or as close as possible)
- **How it works**: Dynamic programming approach treats questions as items and marks as weight
- **Time Complexity**: O(n × targetMarks)
- **Best for**: When you want specific mark targets

### 2. **Greedy Algorithm**
- **Purpose**: Maximize topic coverage with minimum questions
- **How it works**: Iteratively selects questions covering most uncovered topics
- **Time Complexity**: O(n² × t) where t is number of topics
- **Best for**: Comprehensive topic coverage

### 3. **Hashing Algorithm**
- **Purpose**: Fast question deduplication and retrieval
- **How it works**: Uses hash tables to group similar questions and filter by difficulty
- **Time Complexity**: O(n) average case
- **Best for**: Large question banks with quick filtering

---

## 📱 Features in Detail

### Question Notes
- Write notes while solving questions
- Auto-saved with your answers
- Review notes in results

### Real-time Timer
- Countdown timer with visual progress
- Audio warnings at 5 minutes and time-up
- Visual alerts for time milestones

### Question Navigator
- See all question numbers at a glance
- Answered questions marked differently
- Jump to any question instantly

### Topic Filtering
- Filter questions by topic for Algorithms section
- Build custom exams focusing on weak areas
- Practice specific algorithm variations

---

## 🔒 Security Features

- **Session Management** - Secure student session handling via localStorage
- **Input Validation** - All inputs validated on client and server
- **SQL Injection Protection** - Parameterized queries in database operations
- **CORS Protection** - Flask-CORS for secure cross-origin requests

---

## 🐛 Troubleshooting

### Database Connection Failed
```
Solution: Verify MySQL credentials in connection files
- Check MySQL server is running
- Confirm user permissions
- Verify database 'examnest' exists
```

### Port Already in Use
```
Solution: Change Flask port in app.py
from flask import Flask
app = Flask(__name__)
app.run(port=9001)  # or any available port
```

### Algorithm Compilation Errors
```
Solution: Ensure MySQL development libraries are installed
Ubuntu/Debian:
  sudo apt-get install libmysqlclient-dev

macOS:
  brew install mysql-client
```

### Questions Not Loading
```
Solution: Verify database.sql was executed successfully
- Run: mysql -u examuser -p examnest < database.sql
- Check question table: SELECT COUNT(*) FROM questions;
```

---

## 🔄 API Endpoints

| Endpoint | Method | Purpose |
|----------|--------|---------|
| `/api/login` | POST | Student authentication |
| `/api/subjects` | GET | Fetch subjects for course/branch |
| `/api/algorithm-types` | GET | Get available algorithms |
| `/api/topics/{subject}` | GET | Fetch topics for subject |
| `/api/algorithm-topics/{algorithm}` | GET | Fetch topics for algorithm |
| `/api/generate-paper` | POST | Generate question paper |
| `/api/submit-test` | POST | Submit exam and get results |

---

## 📈 Future Enhancements

- [ ] **User Accounts** - Persistent student profiles and history
- [ ] **Performance Analytics** - Detailed progress tracking across exams
- [ ] **Leaderboard** - Competitive ranking system
- [ ] **Mobile App** - Native iOS/Android application
- [ ] **AI-Powered Recommendations** - Smart question suggestions
- [ ] **Video Solutions** - Multimedia explanations for questions
- [ ] **Live Proctoring** - Real-time exam monitoring
- [ ] **Custom Question Upload** - Teacher/Admin question creation

---

## 🤝 Contributing

Contributions are welcome! Please follow these steps:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

---

## 📝 License

This project is licensed under the MIT License - see the LICENSE file for details.

---

## 👤 Author

**Shambhavi170805**

- GitHub: [@Shambhavi170805](https://github.com/Shambhavi170805)
- Repository: [ExamNest](https://github.com/Shambhavi170805/examnest)

---

## 📞 Support & Contact

For issues, suggestions, or questions:
- Open an issue on GitHub
- Check existing issues for solutions
- Review documentation above

---

## 🎓 Learning Outcomes

Using ExamNest, students can:
- ✅ Master algorithm implementation in C++
- ✅ Understand database design and optimization
- ✅ Learn full-stack web development
- ✅ Practice problem-solving with various algorithms
- ✅ Improve exam preparation strategies
- ✅ Build confidence in technical interviews

---

**Last Updated**: July 2026 | **Version**: 1.0.0

---

<div align="center">

### ⭐ Star this project if you find it helpful!

Made with ❤️ by Shambhavi170805

</div>
