#include <iostream>
#include <string>

using namespace std;

class Course {
private:
    string courseCode;
    string courseTitle;
    int credits;

public:
    Course() : courseCode(""), courseTitle(""), credits(0) {}

    Course(string code, string title, int credits)
        : courseCode(code), courseTitle(title), credits(credits) {}

    ~Course() {}

    string getCourseCode() const {
        return courseCode;
    }

    string getCourseTitle() const {
        return courseTitle;
    }

    int getCredits() const {
        return credits;
    }

    void displayCourse() const {
        cout << "Course: [" << courseCode << "] " << courseTitle
             << " | Credits: " << credits << endl;
    }
};

class Person {
protected:
    int id;
    string name;
    string email;

public:
    Person() : id(0), name(""), email("") {}

    Person(int id, string name, string email) : id(id), name(name), email(email) {}

    virtual ~Person() {}

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    string getEmail() const {
        return email;
    }

    void setName(string name) {
        this->name = name;
    }

    void setEmail(string email) {
        this->email = email;
    }

    virtual void displayInfo() const = 0;
};

class Student : public Person {
private:
    double gpa;
    Course* enrolledCourses[10];
    int courseCount;

public:
    Student() : Person(), gpa(0.0), courseCount(0) {
        for (int i = 0; i < 10; i++) {
            enrolledCourses[i] = nullptr;
        }
    }

    Student(int id, string name, string email, double gpa)
        : Person(id, name, email), gpa(gpa), courseCount(0) {
        for (int i = 0; i < 10; i++) {
            enrolledCourses[i] = nullptr;
        }
    }

    ~Student() {}

    double getGpa() const {
        return gpa;
    }

    void setGpa(double gpa) {
        if (gpa >= 0.0 && gpa <= 4.0) {
            this->gpa = gpa;
        }
    }

    void updateGpa(double newGpa) {
        setGpa(newGpa);
    }

    void updateGpa(double totalPoints, int totalCredits) {
        if (totalCredits > 0) {
            setGpa(totalPoints / totalCredits);
        }
    }

    void enrollCourse(Course* course) {
        if (courseCount < 10 && course != nullptr) {
            enrolledCourses[courseCount++] = course;
        }
    }

    void displayInfo() const override {
        cout << "Student ID: " << id << " | Name: " << name
             << " | Email: " << email << " | GPA: " << gpa << endl;
        cout << "Enrolled Courses (" << courseCount << "):" << endl;
        for (int i = 0; i < courseCount; i++) {
            cout << "  - ";
            enrolledCourses[i]->displayCourse();
        }
    }
};

class Professor : public Person {
private:
    string specialization;
    double salary;
    Course* assignedCourse;

public:
    Professor() : Person(), specialization(""), salary(0.0), assignedCourse(nullptr) {}

    Professor(int id, string name, string email, string specialization, double salary)
        : Person(id, name, email), specialization(specialization), salary(salary), assignedCourse(nullptr) {}

    ~Professor() {}

    void assignCourse(Course* course) {
        assignedCourse = course;
    }

    void displayInfo() const override {
        cout << "Professor ID: " << id << " | Name: " << name
             << " | Specialization: " << specialization << " | Salary: $" << salary << endl;
        if (assignedCourse != nullptr) {
            cout << "  Teaching -> ";
            assignedCourse->displayCourse();
        }
    }
};