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

class Department {
private:
string deptName;
Course* deptCourses[10];
int courseTotal;
Person* members[20];
int memberTotal;

public:
Department(string name) : deptName(name), courseTotal(0), memberTotal(0) {
for (int i = 0; i < 10; i++) deptCourses[i] = nullptr;
for (int i = 0; i < 20; i++) members[i] = nullptr;
}

~Department() {  
    for (int i = 0; i < courseTotal; i++) {  
        delete deptCourses[i];  
    }  
}  

void createCourse(string code, string title, int credits) {  
    if (courseTotal < 10) {  
        deptCourses[courseTotal++] = new Course(code, title, credits);  
    }  
}  

Course* getCourse(int index) const {  
    if (index >= 0 && index < courseTotal) {  
        return deptCourses[index];  
    }  
    return nullptr;  
}  

void addMember(Person* person) {  
    if (memberTotal < 20 && person != nullptr) {  
        members[memberTotal++] = person;  
    }  
}  

void showDepartmentReport() const {  
    cout << "==========================================" << endl;  
    cout << "Department: " << deptName << endl;  
    cout << "==========================================" << endl;  
    for (int i = 0; i < memberTotal; i++) {  
        members[i]->displayInfo();  
        cout << "------------------------------------------" << endl;  
    }  
}

};

int main() {
Department aiDept("Artificial Intelligence");

aiDept.createCourse("AI101", "Object-Oriented Programming", 3);  
aiDept.createCourse("AI102", "Knowledge Representation", 3);  

Professor* prof1 = new Professor(501, "Dr. Ahmed Ali", "ahmed@uni.edu.iq", "Artificial Intelligence", 1800.0);  
prof1->assignCourse(aiDept.getCourse(0));  

Student* stu1 = new Student(1001, "Zahraa Bahaa", "zahraa@uni.edu.iq", 3.85);  
stu1->enrollCourse(aiDept.getCourse(0));  
stu1->enrollCourse(aiDept.getCourse(1));  
stu1->updateGpa(15.6, 4);  

aiDept.addMember(prof1);  
aiDept.addMember(stu1);  

aiDept.showDepartmentReport();  

delete prof1;  
delete stu1;  

return 0;