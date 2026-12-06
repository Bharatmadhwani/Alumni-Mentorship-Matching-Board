
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
using namespace std;

class Mentor;

class Student {
private:
    string name;
    vector<string> interests;

public:
    Student(string n = "", vector<string> ints = {})
        : name(n), interests(ints) {}

    string getName() const {
        return name;
    }

    friend int computeMatchScore(const Student& s, const Mentor& m);
};

class Mentor {
private:
    string name;
    vector<string> interests;
    int maxSlots;
    vector<Student> mentees;
    int currentScore;

public:
    Mentor(string n = "", vector<string> ints = {}, int slots = 2)
        : name(n), interests(ints), maxSlots(slots), currentScore(0) {}

    string getName() const {
        return name;
    }

    void setScore(int score) {
        currentScore = score;
    }

    int getScore() const {
        return currentScore;
    }

    Mentor& operator+=(const Student& s) {
        if (mentees.size() >= maxSlots)
            throw runtime_error("Mentor slots are full!");

        mentees.push_back(s);
        return *this;
    }

    bool operator>(const Mentor& other) const {
        return currentScore > other.currentScore;
    }

    void printMentees() const {
        cout << "\nMentor: " << name;
        cout << " (" << mentees.size() << "/" << maxSlots << ")\n";

        if (mentees.empty())
            cout << "No mentees assigned.\n";

        for (const auto& s : mentees)
            cout << "- " << s.getName() << endl;
    }

    friend int computeMatchScore(const Student& s, const Mentor& m);
};

// Friend Function
int computeMatchScore(const Student& s, const Mentor& m) {
    int score = 0;

    for (const string& a : s.interests) {
        for (const string& b : m.interests) {
            if (a == b)
                score++;
        }
    }

    return score;
}

int main() {

    Student s1("Rahul", {"C++", "AI", "Python"});

    Mentor m1("Amit", {"C++", "AI", "Java"}, 2);
    Mentor m2("Priya", {"Python", "Web Development"}, 2);

    cout << "===== ALUMNI MENTORSHIP BOARD =====\n";

    // Calculate matching scores
    m1.setScore(computeMatchScore(s1, m1));
    m2.setScore(computeMatchScore(s1, m2));

    cout << "\nStudent: " << s1.getName() << endl;

    cout << "Amit Match Score: " << m1.getScore() << endl;
    cout << "Priya Match Score: " << m2.getScore() << endl;

    // Compare mentors using >
    if (m1 > m2)
        cout << "\nBest Mentor: " << m1.getName() << endl;
    else
        cout << "\nBest Mentor: " << m2.getName() << endl;

    // Assign student using +=
    try {
        m1 += s1;
        cout << "\nStudent assigned successfully!\n";
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }

    // Display mentor-wise list
    cout << "\n===== MENTOR WISE LIST =====";
    m1.printMentees();
    m2.printMentees();

    return 0;
}
