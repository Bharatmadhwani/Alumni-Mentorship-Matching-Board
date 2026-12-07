
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <limits>
using namespace std;

class Mentor;

// STUDENT CLASS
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

// MENTOR CLASS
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

    // DAY 2: Check available slots
    bool hasSpace() const {
        return mentees.size() < maxSlots;
    }

    int getRemainingSlots() const {
        return maxSlots - (int)mentees.size();
    }

    // Operator overloading +=
    Mentor& operator+=(const Student& s) {
        if (!hasSpace())
            throw runtime_error("Mentor slots are full!");

        mentees.push_back(s);
        return *this;
    }

    // Operator overloading >
    bool operator>(const Mentor& other) const {
        return currentScore > other.currentScore;
    }

    void printMentees() const {
        cout << "\nMentor: " << name;
        cout << " (" << mentees.size() << "/" << maxSlots << " slots)\n";

        if (mentees.empty())
            cout << "No mentees assigned.\n";

        for (const auto& s : mentees)
            cout << "- " << s.getName() << endl;
    }

    friend int computeMatchScore(const Student& s, const Mentor& m);
};

// FRIEND FUNCTION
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

// DAY 2: Take interests from user
vector<string> readInterests() {
    int n;
    vector<string> interests;

    cout << "Number of interests: ";
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; i++) {
        string interest;

        cout << "Interest " << i + 1 << ": ";
        getline(cin, interest);

        interests.push_back(interest);
    }

    return interests;
}

// DAY 2: MATCH BOARD
class MatchBoard {
public:
    static void assignBestMentor(Student& s, vector<Mentor>& mentors) {
        int bestIdx = -1;

        cout << "\nStudent: " << s.getName() << endl;

        for (int i = 0; i < mentors.size(); i++) {
            int score = computeMatchScore(s, mentors[i]);

            mentors[i].setScore(score);

            cout << mentors[i].getName()
                 << " Match Score: " << score << endl;

            // Check slots and compare scores
            if (mentors[i].hasSpace() && score > 0) {
                if (bestIdx == -1 || mentors[i] > mentors[bestIdx]) {
                    bestIdx = i;
                }
            }
        }

        // Assign best available mentor
        if (bestIdx != -1) {
            try {
                mentors[bestIdx] += s;

                cout << "[Matched] " << s.getName()
                     << " -> " << mentors[bestIdx].getName() << endl;

                cout << "Remaining Slots: "
                     << mentors[bestIdx].getRemainingSlots() << endl;
            }
            catch (const exception& e) {
                cout << "[Error] " << e.what() << endl;
            }
        }
        else {
            cout << "[Unmatched] No available mentor for "
                 << s.getName() << endl;
        }
    }
};

// MAIN FUNCTION
int main() {
    int mentorCount, studentCount;

    vector<Mentor> mentors;
    vector<Student> students;

    cout << "===== ALUMNI MENTORSHIP BOARD =====\n";

    // INPUT MENTORS
    cout << "\nEnter number of mentors: ";
    cin >> mentorCount;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < mentorCount; i++) {
        string name;
        int slots;

        cout << "\nMentor " << i + 1 << " Name: ";
        getline(cin, name);

        cout << "Maximum Slots: ";
        cin >> slots;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter mentor interests:\n";
        vector<string> interests = readInterests();

        mentors.emplace_back(name, interests, slots);
    }

    // INPUT STUDENTS
    cout << "\nEnter number of students: ";
    cin >> studentCount;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < studentCount; i++) {
        string name;

        cout << "\nStudent " << i + 1 << " Name: ";
        getline(cin, name);

        cout << "Enter student interests:\n";
        vector<string> interests = readInterests();

        students.emplace_back(name, interests);
    }

    // MATCHING PROCESS
    cout << "\n===== MATCHING RESULTS =====\n";

    for (Student& s : students) {
        MatchBoard::assignBestMentor(s, mentors);
    }

    // DISPLAY MENTOR-WISE LIST
    cout << "\n===== MENTOR WISE LIST =====\n";

    for (const Mentor& m : mentors) {
        m.printMentees();
    }

    return 0;
}
