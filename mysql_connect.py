import mysql.connector

# 🔹 Step 1: Connect to MySQL
conn = mysql.connector.connect(
    host="127.0.0.1",   # IMPORTANT (use same in Workbench)
    user="examuser",    # your username
    password="ExamPass!23"  # your password
)

cursor = conn.cursor()

# 🔹 Step 2: Create Database
cursor.execute("CREATE DATABASE IF NOT EXISTS examnest")

# 🔹 Step 3: Use Database
cursor.execute("USE examnest")

# 🔹 Step 4: Create Table
cursor.execute("""
CREATE TABLE IF NOT EXISTS questions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    title VARCHAR(255),
    difficulty VARCHAR(20),
    topic VARCHAR(50)
)
""")

# 🔹 Step 5: Insert Data
cursor.execute("""
INSERT INTO questions (title, difficulty, topic)
VALUES
('Two Sum', 'Easy', 'Array'),
('Binary Search', 'Medium', 'Searching'),
('Merge Intervals', 'Medium', 'Greedy')
""")

# 🔹 Step 6: Commit changes
conn.commit()

# 🔹 Step 7: Show Tables
cursor.execute("SHOW TABLES")
print("Tables in examnest:")
for table in cursor:
    print(table)

# 🔹 Step 8: Show Data
cursor.execute("SELECT * FROM questions")
print("\nData inside questions:")
for row in cursor:
    print(row)

# 🔹 Step 9: Close connection
cursor.close()
conn.close()