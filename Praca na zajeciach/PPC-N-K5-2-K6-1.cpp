#include <iostream>
#include <string>
#include <vector>
#include <exception>

using namespace std;

class EmployeeException : public exception {
protected:
    string msg;
public:
    EmployeeException(const string& m) : msg(m) {}
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

class InvalidSalaryException : public EmployeeException {
public:
    InvalidSalaryException(const string& m) : EmployeeException(m) {}
};

class IReportable {
public:
    virtual ~IReportable() = default;
    virtual string getReport() const = 0;
};

class Task {
public:
    string description;
    int priority;
    Task(string desc, int prio) : description(desc), priority(prio) {}
};

class Employee : public IReportable {
protected:
    int id;
    string name;
    vector<Task> tasks;
public:
    Employee(int i, string n) : id(i), name(n) {}
    virtual ~Employee() {
        cout << "Destruktor Employee" << endl;
    }
    void assignTask(const string& desc, int prio) {
        tasks.push_back(Task(desc, prio));
    }
    virtual void display() const {
        cout << "Employee: " << name << ", ID: " << id << endl;
    }
    virtual double calculate_salary() const = 0;
    string getReport() const override {
        return "Report for " + name + " (ID: " + to_string(id) + ")";
    }
};

class Manager final : public Employee {
private:
    double base_salary;
    float bonus_percentage;
public:
    Manager(int i, string n, double sal, float b) : Employee(i, n), base_salary(sal), bonus_percentage(b) {
        if (base_salary < 4000.0) {
            throw InvalidSalaryException("Error: Salary " + to_string(base_salary) + " is below minimum 4000.");
        }
    }
    ~Manager() {
        cout << "Destruktor Manager" << endl;
    }
    void display() const override {
        cout << "Manager: " << name << ", ID: " << id << ", Salary: " << base_salary << ", Bonus: " << bonus_percentage << "%" << endl;
    }
    double calculate_salary() const final {
        return base_salary + (base_salary * (bonus_percentage / 100.0));
    }
    void scheduleMeeting() const {
        cout << name << " is scheduling a meeting." << endl;
    }
};

class Developer : public Employee {
private:
    double hourly_rate;
    int hours_worked;
public:
    Developer(int i, string n, double rate, int hours) : Employee(i, n), hourly_rate(rate), hours_worked(hours) {}
    ~Developer() {
        cout << "Destruktor Developer" << endl;
    }
    void display() const override {
        cout << "Developer: " << name << ", ID: " << id << ", Rate: " << hourly_rate << ", Hours: " << hours_worked << endl;
    }
    double calculate_salary() const override {
        return hourly_rate * hours_worked;
    }
};

void printReport(const IReportable& obj) {
    cout << obj.getReport() << endl;
}

template <typename T>
T znajdzWiekszy(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    cout << "--- Zadanie 1, 3, 4 ---" << endl;
    vector<Employee*> staff;
    staff.push_back(new Manager(1, "Jan Kowalski", 5500.0, 15.0f));
    staff.push_back(new Developer(2, "Adam Nowak", 50.0, 160));
    staff.push_back(new Manager(3, "Ewa Nowak", 6000.0, 20.0f));
    staff.push_back(new Developer(4, "Piotr Kos", 45.0, 150));

    double total_salaries = 0;
    for (Employee* e : staff) {
        e->display();
        total_salaries += e->calculate_salary();
        
        Manager* m = dynamic_cast<Manager*>(e);
        if (m != nullptr) {
            m->scheduleMeeting();
        } else {
            cout << "To nie jest Manager" << endl;
        }
    }
    cout << "Total salaries: " << total_salaries << endl;

    cout << "\n--- Zadanie 5 ---" << endl;
    for (Employee* e : staff) {
        printReport(*e);
    }

    for (Employee* e : staff) {
        delete e;
    }
    staff.clear();

    cout << "\n--- Zadanie 7 ---" << endl;
    cout << znajdzWiekszy(12, 42) << endl;

    cout << "\n--- Zadanie 8 & 9 ---" << endl;
    try {
        Manager bad_mgr(5, "Stefan Burczymucha", 3500.0, 5.0f);
    }
    catch (const InvalidSalaryException& e) {
        cout << "Caught InvalidSalaryException: " << e.what() << endl;
    }
    catch (const EmployeeException& e) {
        cout << "Caught EmployeeException: " << e.what() << endl;
    }
    catch (const exception& e) {
        cout << "Caught std::exception: " << e.what() << endl;
    }

    return 0;
}
