#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <cctype>
#include <sstream>
using namespace std;

// Utility functions for clearing screen and pausing
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    cout << "\nPress enter to continue...";
    cin.ignore();
    cin.get();
}

// Forward declarations for classes
class Student;
class Question;
class Exam;
class Admin;

// Constants
const int MAX_STUDENTS = 100;
const int MAX_QUESTIONS = 100;
const int MAX_NAME_LENGTH = 50;
const int MAX_PASSWORD_LENGTH = 20;
const int MAX_QUESTION_LENGTH = 512;
const int MAX_OPTION_LENGTH = 256;
const int MAX_OPTIONS = 4;

//**********************************************************************
// Class: Student
//**********************************************************************
class Student {
private:
    int id;
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int score;
public:
    Student() {
        id = 0;
        strcpy(name, "");
        strcpy(password, "");
        score = 0;
    }
    void setID(int sid) { id = sid; }
    int getID() const { return id; }
    void setName(const char* sname) { strncpy(name, sname, MAX_NAME_LENGTH-1); name[MAX_NAME_LENGTH-1] = '\0'; }
    const char* getName() const { return name; }
    void setPassword(const char* spassword) { strncpy(password, spassword, MAX_PASSWORD_LENGTH-1); password[MAX_PASSWORD_LENGTH-1] = '\0'; }
    const char* getPassword() const { return password; }
    void setScore(int s) { score = s; }
    int getScore() const { return score; }

    // Static helper: load all students from text file into an array.
    static bool loadAllStudents(Student arr[], int &count) {
        ifstream file("students.txt");
        if (!file) {
            count = 0;
            return true; // No file yet means no students.
        }
        string line;
        count = 0;
        while(getline(file, line)) {
            if(line.empty())
                continue;
            istringstream iss(line);
            string token;
            // Expected format: id|name|password|score
            getline(iss, token, '|');
            arr[count].id = atoi(token.c_str());
            getline(iss, token, '|');
            strncpy(arr[count].name, token.c_str(), MAX_NAME_LENGTH-1);
            arr[count].name[MAX_NAME_LENGTH-1] = '\0';
            getline(iss, token, '|');
            strncpy(arr[count].password, token.c_str(), MAX_PASSWORD_LENGTH-1);
            arr[count].password[MAX_PASSWORD_LENGTH-1] = '\0';
            getline(iss, token, '|');
            arr[count].score = atoi(token.c_str());
            count++;
            if(count >= MAX_STUDENTS)
                break;
        }
        file.close();
        return true;
    }

    // Register a new student by saving to file (text mode)
    bool registerStudent() {
        ofstream file("students.txt", ios::out | ios::app);
        if (!file) {
            cout << "Error: Unable to open students file for writing." << endl;
            return false;
        }
        // Format: id|name|password|score
        file << id << "|"
             << name << "|"
             << password << "|"
             << score << "\n";
        file.close();
        return true;
    }

    // Login a student by id and password (text mode)
    bool loginStudent(int sid, const char* spassword) {
        ifstream file("students.txt");
        if (!file) {
            cout << "Error: Unable to open students file for reading." << endl;
            return false;
        }
        string line;
        bool found = false;
        while(getline(file, line)) {
            if(line.empty())
                continue;
            istringstream iss(line);
            string token;
            int fileID;
            char fileName[MAX_NAME_LENGTH];
            char filePassword[MAX_PASSWORD_LENGTH];
            int fileScore;
            // Parse the fields
            getline(iss, token, '|');
            fileID = atoi(token.c_str());
            getline(iss, token, '|');
            strncpy(fileName, token.c_str(), MAX_NAME_LENGTH-1);
            fileName[MAX_NAME_LENGTH-1] = '\0';
            getline(iss, token, '|');
            strncpy(filePassword, token.c_str(), MAX_PASSWORD_LENGTH-1);
            filePassword[MAX_PASSWORD_LENGTH-1] = '\0';
            getline(iss, token, '|');
            fileScore = atoi(token.c_str());
            if(fileID == sid && strcmp(filePassword, spassword) == 0) {
                id = fileID;
                strncpy(name, fileName, MAX_NAME_LENGTH);
                strncpy(password, filePassword, MAX_PASSWORD_LENGTH);
                score = fileScore;
                found = true;
                break;
            }
        }
        file.close();
        return found;
    }

    // Update student record in file (text mode)
    bool updateScore() {
        Student arr[MAX_STUDENTS];
        int count = 0;
        if(!loadAllStudents(arr, count)) {
            cout << "Error reading students file for update." << endl;
            return false;
        }
        bool updated = false;
        for (int i = 0; i < count; i++) {
            if(arr[i].getID() == id) {
                arr[i].score = score;
                updated = true;
                break;
            }
        }
        if (!updated)
            return false;
        ofstream file("students.txt", ios::out);
        if (!file) {
            cout << "Error: Unable to open students file for rewriting." << endl;
            return false;
        }
        for (int i = 0; i < count; i++) {
            file << arr[i].id << "|"
                 << arr[i].name << "|"
                 << arr[i].password << "|"
                 << arr[i].score << "\n";
        }
        file.close();
        return true;
    }

    // Display student information
    void displayInfo() const {
        cout << "Student ID: " << id << endl;
        cout << "Name      : " << name << endl;
        cout << "Score     : " << score << endl;
    }
};

//**********************************************************************
// Class: Question
//**********************************************************************
class Question {
private:
    int qid;
    char text[MAX_QUESTION_LENGTH];
    char options[MAX_OPTIONS][MAX_OPTION_LENGTH];
    int correctOption;  // 1-indexed
    int marks;
public:
    Question() {
        qid = 0;
        strcpy(text, "");
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(options[i], "");
        }
        correctOption = 0;
        marks = 0;
    }
    void setQID(int id) { qid = id; }
    int getQID() const { return qid; }
    void setText(const char* qtext) { strncpy(text, qtext, MAX_QUESTION_LENGTH-1); text[MAX_QUESTION_LENGTH-1] = '\0'; }
    const char* getText() const { return text; }
    void setOption(int index, const char* opt) {
        if (index >= 0 && index < MAX_OPTIONS) {
            strncpy(options[index], opt, MAX_OPTION_LENGTH-1);
            options[index][MAX_OPTION_LENGTH-1] = '\0';
        }
    }
    const char* getOption(int index) const {
        if (index >= 0 && index < MAX_OPTIONS)
            return options[index];
        return "";
    }
    void setCorrectOption(int opt) { correctOption = opt; }
    int getCorrectOption() const { return correctOption; }
    void setMarks(int m) { marks = m; }
    int getMarks() const { return marks; }

    // Write question to file in text mode (fields separated by '|')
    bool writeToFile() {
        ofstream file("questions.txt", ios::out | ios::app);
        if (!file) {
            cout << "Error: Unable to open questions file for writing." << endl;
            return false;
        }
        // Format: qid|text|option1|option2|option3|option4|correctOption|marks
        file << qid << "|"
             << text << "|"
             << options[0] << "|"
             << options[1] << "|"
             << options[2] << "|"
             << options[3] << "|"
             << correctOption << "|"
             << marks << "\n";
        file.close();
        return true;
    }

    // Static helper: load all questions from text file into an array
    static bool loadAllQuestions(Question arr[], int &count) {
        ifstream file("questions.txt");
        if (!file) {
            count = 0;
            return true;
        }
        string line;
        count = 0;
        while(getline(file, line)) {
            if(line.empty())
                continue;
            istringstream iss(line);
            string token;
            // Read fields using '|' as delimiter
            getline(iss, token, '|');
            arr[count].qid = atoi(token.c_str());
            getline(iss, token, '|');
            strncpy(arr[count].text, token.c_str(), MAX_QUESTION_LENGTH-1);
            arr[count].text[MAX_QUESTION_LENGTH-1] = '\0';
            for (int i = 0; i < MAX_OPTIONS; i++) {
                getline(iss, token, '|');
                strncpy(arr[count].options[i], token.c_str(), MAX_OPTION_LENGTH-1);
                arr[count].options[i][MAX_OPTION_LENGTH-1] = '\0';
            }
            getline(iss, token, '|');
            arr[count].correctOption = atoi(token.c_str());
            getline(iss, token, '|');
            arr[count].marks = atoi(token.c_str());
            count++;
            if(count >= MAX_QUESTIONS)
                break;
        }
        file.close();
        return true;
    }

    // Update question in file (text mode version)
    bool updateInFile() {
        Question arr[MAX_QUESTIONS];
        int count = 0;
        if (!loadAllQuestions(arr, count)) {
            cout << "Error reading questions file for update.\n";
            return false;
        }
        bool updated = false;
        for (int i = 0; i < count; i++) {
            if (arr[i].getQID() == qid) {
                arr[i] = *this;
                updated = true;
                break;
            }
        }
        if (!updated)
            return false;
        ofstream file("questions.txt", ios::out);
        if (!file) {
            cout << "Error: Unable to open questions file for rewriting.\n";
            return false;
        }
        for (int i = 0; i < count; i++) {
            file << arr[i].qid << "|"
                 << arr[i].text << "|"
                 << arr[i].options[0] << "|"
                 << arr[i].options[1] << "|"
                 << arr[i].options[2] << "|"
                 << arr[i].options[3] << "|"
                 << arr[i].correctOption << "|"
                 << arr[i].marks << "\n";
        }
        file.close();
        return true;
    }

    // Delete question from file (text mode version)
    static bool deleteQuestion(int qid) {
        Question arr[MAX_QUESTIONS];
        int count = 0;
        if (!loadAllQuestions(arr, count)) {
            cout << "Error reading questions file for deletion.\n";
            return false;
        }
        bool found = false;
        int newCount = 0;
        Question newArr[MAX_QUESTIONS];
        for (int i = 0; i < count; i++) {
            if (arr[i].getQID() == qid) {
                found = true;
                continue;
            }
            newArr[newCount++] = arr[i];
        }
        if (!found)
            return false;
        ofstream file("questions.txt", ios::out);
        if (!file) {
            cout << "Error: Unable to open questions file for rewriting after deletion.\n";
            return false;
        }
        for (int i = 0; i < newCount; i++) {
            file << newArr[i].qid << "|"
                 << newArr[i].text << "|"
                 << newArr[i].options[0] << "|"
                 << newArr[i].options[1] << "|"
                 << newArr[i].options[2] << "|"
                 << newArr[i].options[3] << "|"
                 << newArr[i].correctOption << "|"
                 << newArr[i].marks << "\n";
        }
        file.close();
        return true;
    }

    // Display question details (for admin review)
    void displayQuestion() const {
        cout << "QID: " << qid << endl;
        cout << "Question: " << text << endl;
        for (int i = 0; i < MAX_OPTIONS; i++) {
            cout << "Option " << (i+1) << ": " << options[i] << endl;
        }
        cout << "Correct Option: " << correctOption << endl;
        cout << "Marks: " << marks << endl;
    }
};

//**********************************************************************
// Class: Exam
//**********************************************************************
class Exam {
private:
    Question questions[MAX_QUESTIONS];
    int totalQuestions;
    int studentScore;
    int studentAnswers[MAX_QUESTIONS]; // store answer chosen by student (1-indexed, 0 means not answered)
public:
    Exam() {
        totalQuestions = 0;
        studentScore = 0;
        for (int i = 0; i < MAX_QUESTIONS; i++)
            studentAnswers[i] = 0;
    }

    // Load questions from text file into the exam
    void loadQuestions() {
        if (!Question::loadAllQuestions(questions, totalQuestions)) {
            cout << "Error: Unable to load questions.\n";
        }
    }

    // Administer the exam to a student and record answers
    void giveExam() {
        if (totalQuestions == 0) {
            cout << "No questions available in the exam. Please contact administrator." << endl;
            return;
        }
        studentScore = 0;
        for (int i = 0; i < totalQuestions; i++) {
            clearScreen();
            cout << "Question " << (i + 1) << " of " << totalQuestions << ":\n";
            cout << questions[i].getText() << "\n\n";
            for (int j = 0; j < MAX_OPTIONS; j++) {
                cout << (j + 1) << ". " << questions[i].getOption(j) << "\n";
            }
            cout << "\nEnter your answer (1-" << MAX_OPTIONS << ", 0 to skip): ";
            int answer;
            while (!(cin >> answer) || answer < 0 || answer > MAX_OPTIONS) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Enter answer (1-" << MAX_OPTIONS << ", 0 to skip): ";
            }
            studentAnswers[i] = answer;
            cin.ignore(1000, '\n');
        }
    }

    // Evaluate the exam by comparing student answers with correct answers
    int evaluateExam() {
        studentScore = 0;
        for (int i = 0; i < totalQuestions; i++) {
            if (studentAnswers[i] == questions[i].getCorrectOption()) {
                studentScore += questions[i].getMarks();
            }
        }
        return studentScore;
    }

    // Display exam review after evaluation
    void reviewExam() const {
        cout << "\nExam Review:\n";
        for (int i = 0; i < totalQuestions; i++) {
            cout << "\nQuestion " << (i + 1) << ":\n";
            cout << questions[i].getText() << "\n";
            for (int j = 0; j < MAX_OPTIONS; j++) {
                cout << (j + 1) << ". " << questions[i].getOption(j) << "\n";
            }
            cout << "Correct Answer: " << questions[i].getCorrectOption() << "\n";
            cout << "Your Answer   : " << studentAnswers[i] << "\n";
        }
    }

    // Display final result
    void displayResult() const {
        cout << "\nYour Total Score: " << studentScore << "\n";
    }

    // Get total score value
    int getScore() const { return studentScore; }

    // Get total number of questions loaded
    int getTotalQuestions() const { return totalQuestions; }
};

//**********************************************************************
// Class: Admin
//**********************************************************************
class Admin {
private:
    const char* adminUsername;
    const char* adminPassword;
public:
    Admin() {
        adminUsername = "admin";
        adminPassword = "password";
    }

    // Validate admin login credentials
    bool loginAdmin(const char* username, const char* password) {
        return (strcmp(username, adminUsername) == 0 && strcmp(password, adminPassword) == 0);
    }

    // Admin Portal Menu: Merge basic and extended features
    void adminMenu() {
        int choice;
        while (true) {
            clearScreen();
            cout << "----- Admin Portal -----\n";
            cout << "1. Add New Question\n";
            cout << "2. View All Questions\n";
            cout << "3. Update Question\n";
            cout << "4. Delete Question\n";
            cout << "5. View Detailed Student Profile\n";
            cout << "6. Export Exam Results (CSV Format)\n";
            cout << "7. Exit Admin Menu\n";
            cout << "Enter your choice: ";
            cin >> choice;
            cin.ignore(1000, '\n');
            switch (choice) {
                case 1:
                    {
                        Question q;
                        int id;
                        char qtext[MAX_QUESTION_LENGTH];
                        char opt[MAX_OPTION_LENGTH];
                        int correct;
                        int marks;

                        cout << "\nEnter question ID: ";
                        cin >> id;
                        cin.ignore(1000, '\n');
                        q.setQID(id);

                        cout << "Enter question text: ";
                        cin.getline(qtext, MAX_QUESTION_LENGTH);
                        q.setText(qtext);

                        for (int i = 0; i < MAX_OPTIONS; i++) {
                            cout << "Enter option " << (i + 1) << ": ";
                            cin.getline(opt, MAX_OPTION_LENGTH);
                            q.setOption(i, opt);
                        }
                        cout << "Enter correct option number (1-" << MAX_OPTIONS << "): ";
                        while (!(cin >> correct) || correct < 1 || correct > MAX_OPTIONS) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "Invalid input. Enter correct option (1-" << MAX_OPTIONS << "): ";
                        }
                        q.setCorrectOption(correct);
                        cout << "Enter marks for this question: ";
                        while (!(cin >> marks) || marks < 0) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "Invalid input. Enter marks: ";
                        }
                        q.setMarks(marks);
                        cin.ignore(1000, '\n');
                        if (q.writeToFile())
                            cout << "Question added successfully.\n";
                        else
                            cout << "Error adding question.\n";
                        pauseScreen();
                    }
                    break;
                case 2:
                    {
                        Question arr[MAX_QUESTIONS];
                        int count = 0;
                        if (!Question::loadAllQuestions(arr, count)) {
                            cout << "Error loading questions.\n";
                        } else {
                            cout << "\nAll Questions:\n";
                            for (int i = 0; i < count; i++) {
                                cout << "------------------------------------------\n";
                                arr[i].displayQuestion();
                            }
                        }
                        pauseScreen();
                    }
                    break;
                case 3:
                    {
                        int id;
                        cout << "\nEnter the Question ID to update: ";
                        cin >> id;
                        cin.ignore(1000, '\n');
                        Question q;
                        q.setQID(id);
                        // Load existing question for preview
                        Question arr[MAX_QUESTIONS];
                        int count = 0;
                        if (!Question::loadAllQuestions(arr, count)) {
                            cout << "Error reading questions file.\n";
                            pauseScreen();
                            break;
                        }
                        bool found = false;
                        for (int i = 0; i < count; i++) {
                            if (arr[i].getQID() == id) {
                                found = true;
                                cout << "Current details:\n";
                                arr[i].displayQuestion();
                                q = arr[i];
                                break;
                            }
                        }
                        if (!found) {
                            cout << "Question with ID " << id << " not found.\n";
                            pauseScreen();
                            break;
                        }
                        cout << "\nEnter new question text: ";
                        char newText[MAX_QUESTION_LENGTH];
                        cin.getline(newText, MAX_QUESTION_LENGTH);
                        q.setText(newText);
                        for (int i = 0; i < MAX_OPTIONS; i++) {
                            cout << "Enter new text for option " << (i+1) << ": ";
                            char newOpt[MAX_OPTION_LENGTH];
                            cin.getline(newOpt, MAX_OPTION_LENGTH);
                            q.setOption(i, newOpt);
                        }
                        int newCorrect, newMarks;
                        cout << "Enter new correct option (1-" << MAX_OPTIONS << "): ";
                        while (!(cin >> newCorrect) || newCorrect < 1 || newCorrect > MAX_OPTIONS) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "Invalid input. Enter new correct option: ";
                        }
                        q.setCorrectOption(newCorrect);
                        cout << "Enter new marks for the question: ";
                        while (!(cin >> newMarks) || newMarks < 0) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "Invalid input. Enter new marks: ";
                        }
                        q.setMarks(newMarks);
                        cin.ignore(1000, '\n');
                        if (q.updateInFile())
                            cout << "Question updated successfully.\n";
                        else
                            cout << "Error updating question.\n";
                        pauseScreen();
                    }
                    break;
                case 4:
                    {
                        int id;
                        cout << "\nEnter the Question ID to delete: ";
                        cin >> id;
                        cin.ignore(1000, '\n');
                        if (Question::deleteQuestion(id))
                            cout << "Question deleted successfully.\n";
                        else
                            cout << "Question with ID " << id << " not found.\n";
                        pauseScreen();
                    }
                    break;
                case 5:
                    {
                        int id;
                        cout << "Enter Student ID to view detailed profile: ";
                        cin >> id;
                        cin.ignore(1000, '\n');
                        ifstream file("students.txt");
                        if (!file) {
                            cout << "Error: Unable to open students file for profile viewing.\n";
                            pauseScreen();
                            break;
                        }
                        bool found = false;
                        string line;
                        while(getline(file, line)) {
                            if(line.empty())
                                continue;
                            istringstream iss(line);
                            string token;
                            int fileID;
                            getline(iss, token, '|');
                            fileID = atoi(token.c_str());
                            if(fileID == id) {
                                cout << "\n----- Detailed Student Profile -----\n";
                                cout << line << "\n";
                                found = true;
                                break;
                            }
                        }
                        file.close();
                        if (!found)
                            cout << "Student with ID " << id << " not found.\n";
                        pauseScreen();
                    }
                    break;
                case 6:
                    {
                        ifstream file("students.txt");
                        ofstream exportFile("exam_results.csv");
                        if (!file || !exportFile) {
                            cout << "Error: Unable to open files for exporting results.\n";
                            pauseScreen();
                            break;
                        }
                        exportFile << "StudentID,Name,Score\n";
                        string line;
                        while(getline(file, line)) {
                            if(line.empty())
                                continue;
                            istringstream iss(line);
                            string idStr, nameStr, passwordStr, scoreStr;
                            getline(iss, idStr, '|');
                            getline(iss, nameStr, '|');
                            getline(iss, passwordStr, '|'); // password not exported
                            getline(iss, scoreStr, '|');
                            exportFile << idStr << "," << nameStr << "," << scoreStr << "\n";
                        }
                        file.close();
                        exportFile.close();
                        cout << "Exam results exported to exam_results.csv successfully.\n";
                        pauseScreen();
                    }
                    break;
                case 7:
                    return;
                default:
                    cout << "Invalid choice. Try again.\n";
                    pauseScreen();
            }
        }
    }
};

//**********************************************************************
// Additional Utility Functions for Menus and Input Validation
//**********************************************************************
int generateStudentID() {
    int id = 0;
    Student arr[MAX_STUDENTS];
    int count = 0;
    if (Student::loadAllStudents(arr, count)) {
        for (int i = 0; i < count; i++) {
            if (arr[i].getID() > id)
                id = arr[i].getID();
        }
    }
    return id + 1;
}

void studentRegistration() {
    clearScreen();
    Student s;
    int newID = generateStudentID();
    s.setID(newID);
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    cout << "----- Student Registration -----\n";
    cout << "Your new Student ID is: " << newID << "\n";
    cout << "Enter your full name: ";
    cin.getline(name, MAX_NAME_LENGTH);
    s.setName(name);
    cout << "Enter your password: ";
    cin.getline(password, MAX_PASSWORD_LENGTH);
    s.setPassword(password);
    if (s.registerStudent())
        cout << "Registration successful! Please remember your Student ID and password.\n";
    else
        cout << "Registration failed. Please try again.\n";
    pauseScreen();
}

bool studentLogin(Student &loggedInStudent) {
    clearScreen();
    int id;
    char password[MAX_PASSWORD_LENGTH];
    cout << "----- Student Login -----\n";
    cout << "Enter Student ID: ";
    cin >> id;
    cin.ignore(1000, '\n');
    cout << "Enter Password: ";
    cin.getline(password, MAX_PASSWORD_LENGTH);
    if (loggedInStudent.loginStudent(id, password)) {
        cout << "Login successful. Welcome, " << loggedInStudent.getName() << "!\n";
        pauseScreen();
        return true;
    } else {
        cout << "Invalid Student ID or Password.\n";
        pauseScreen();
        return false;
    }
}

void studentExamInterface(Student &s) {
    Exam exam;
    exam.loadQuestions();
    if (exam.getTotalQuestions() == 0) {
        cout << "No exam is currently available. Contact your administrator.\n";
        pauseScreen();
        return;
    }
    clearScreen();
    cout << "----- Exam Begins -----\n";
    cout << "You have " << exam.getTotalQuestions() << " questions to answer.\n";
    pauseScreen();
    exam.giveExam();
    int score = exam.evaluateExam();
    s.setScore(score);
    s.updateScore();
    clearScreen();
    exam.displayResult();
    exam.reviewExam();
    cout << "\nExam Completed. Your score is: " << score << "\n";
    pauseScreen();
}

void studentMenu() {
    Student s;
    int choice;
    while (true) {
        clearScreen();
        cout << "----- Student Menu -----\n";
        cout << "1. Register\n";
        cout << "2. Login and Take Exam\n";
        cout << "3. View Profile\n";
        cout << "4. Logout and Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');
        switch (choice) {
            case 1:
                studentRegistration();
                break;
            case 2:
                if (studentLogin(s))
                    studentExamInterface(s);
                break;
            case 3:
                clearScreen();
                s.displayInfo();
                pauseScreen();
                break;
            case 4:
                return;
            default:
                cout << "Invalid choice. Please try again.\n";
                pauseScreen();
        }
    }
}

void adminPortal() {
    Admin admin;
    int choice;
    char username[30];
    char password[30];
    clearScreen();
    cout << "----- Admin Login -----\n";
    cout << "Enter username: ";
    cin.getline(username, 30);
    cout << "Enter password: ";
    cin.getline(password, 30);
    if (!admin.loginAdmin(username, password)) {
        cout << "Invalid admin credentials.\n";
        pauseScreen();
        return;
    }
    admin.adminMenu();
}

//**********************************************************************
// Main Menu Functionality
//**********************************************************************
int mainExtended() {
    int mainChoice;
    bool exitSystem = false;
    while (!exitSystem) {
        clearScreen();
        cout << "==========================================\n";
        cout << "          Examination System v2.0\n";
        cout << "==========================================\n";
        cout << "1. Student Portal\n";
        cout << "2. Admin Portal\n";
        cout << "3. View Registered Students\n";
        cout << "4. Reset Student Scores\n";
        cout << "5. Exam Statistics\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> mainChoice;
        cin.ignore(1000, '\n');
        switch (mainChoice) {
            case 1:
                studentMenu();
                break;
            case 2:
                adminPortal();
                break;
            case 3:
                {
                    ifstream file("students.txt");
                    if (!file) {
                        cout << "Error: Unable to open students file.\n";
                    } else {
                        string line;
                        cout << "\n----- Registered Students -----\n";
                        while(getline(file, line)) {
                            if(line.empty())
                                continue;
                            cout << line << "\n";
                        }
                        file.close();
                    }
                    pauseScreen();
                }
                break;
            case 4:
                {
                    Student arr[MAX_STUDENTS];
                    int count = 0;
                    if(!Student::loadAllStudents(arr, count)) {
                        cout << "Error reading students file for score reset.\n";
                        break;
                    }
                    for (int i = 0; i < count; i++) {
                        arr[i].setScore(0);
                    }
                    ofstream file("students.txt", ios::out);
                    if (!file) {
                        cout << "Error: Unable to open students file for rewriting.\n";
                        break;
                    }
                    for (int i = 0; i < count; i++) {
                        file << arr[i].getID() << "|"
                             << arr[i].getName() << "|"
                             << arr[i].getPassword() << "|"
                             << arr[i].getScore() << "\n";
                    }
                    file.close();
                    cout << "All student scores have been reset.\n";
                    pauseScreen();
                }
                break;
            case 5:
                {
                    ifstream file("students.txt");
                    if (!file) {
                        cout << "Error: Unable to open students file for statistics.\n";
                        break;
                    }
                    Student arr[MAX_STUDENTS];
                    int count = 0;
                    if(!Student::loadAllStudents(arr, count)) {
                        cout << "Error reading students file for statistics.\n";
                        break;
                    }
                    if (count == 0) {
                        cout << "No student records found.\n";
                    } else {
                        int totalScore = 0;
                        int highest = 0;
                        int lowest = 1000000;
                        for (int i = 0; i < count; i++) {
                            int sc = arr[i].getScore();
                            totalScore += sc;
                            if (sc > highest)
                                highest = sc;
                            if (sc < lowest)
                                lowest = sc;
                        }
                        double average = static_cast<double>(totalScore) / count;
                        cout << "\n----- Exam Statistics -----\n";
                        cout << "Total Students: " << count << "\n";
                        cout << "Average Score : " << fixed << setprecision(2) << average << "\n";
                        cout << "Highest Score : " << highest << "\n";
                        cout << "Lowest Score  : " << lowest << "\n";
                    }
                    pauseScreen();
                }
                break;
            case 6:
                exitSystem = true;
                cout << "Exiting the Examination System. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select again.\n";
                pauseScreen();
        }
    }
    return 0;
}

//**********************************************************************
// Main Function
//**********************************************************************
int main() {
    return mainExtended();
}
