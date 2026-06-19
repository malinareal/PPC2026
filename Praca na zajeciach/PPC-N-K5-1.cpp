#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Task {
public:
    string description;
    int priority;
    Task(string desc, int prio) : description(desc), priority(prio) {}
};

class Employee {
protected:
    const int id;
    string name;
    static int active_instances;
    vector<Task> tasks;
public:
    Employee(int i, string n) : id(i), name(n) {
        active_instances++;
    }
    virtual ~Employee() {
        active_instances--;
    }
    static int get_active_instances() {
        return active_instances;
    }
    void assignTask(const string& desc, int prio) {
        tasks.push_back(Task(desc, prio));
    }
    virtual void display() const {
        cout << "ID: " << id << ", Name: " << name << endl;
        cout << "Tasks:" << endl;
        for (const auto& t : tasks) {
            cout << " - " << t.description << " (prio: " << t.priority << ")" << endl;
        }
    }
};

int Employee::active_instances = 0;

class Manager : public Employee {
private:
    float bonus_percentage;
public:
    Manager(int i, string n, float b) : Employee(i, n), bonus_percentage(b) {}
    void display() const override {
        cout << "Manager: " << name << ", ID: " << id << ", Bonus: " << bonus_percentage << "%" << endl;
        cout << "Tasks:" << endl;
        for (const auto& t : tasks) {
            cout << " - " << t.description << " (prio: " << t.priority << ")" << endl;
        }
    }
};

class Window {
private:
    int width;
    int height;
    string title;
public:
    Window(int w, int h, string t) : width(w), height(h), title(t) {}
    Window(int w, int h) : Window(w, h, "Untitled") {}
    Window() : Window(800, 600) {}
    void show() const {
        cout << "Window: " << title << " (" << width << "x" << height << ")" << endl;
    }
};

class Buffer {
private:
    int* data;
    int size;
public:
    Buffer(int s) : size(s) {
        data = new int[size];
        cout << "Allocated " << size << endl;
    }
    ~Buffer() {
        delete[] data;
        cout << "Deallocated" << endl;
    }
};

template <typename T>
T znajdzWiekszy(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    cout << "--- Zadanie 1 & 4 ---" << endl;
    cout << "Initial active instances: " << Employee::get_active_instances() << endl;
    {
        Employee emp1(1, "Jan Kowalski");
        emp1.display();
        cout << "Active instances: " << Employee::get_active_instances() << endl;
    }
    cout << "Active instances after block: " << Employee::get_active_instances() << endl;

    cout << "\n--- Zadanie 2 ---" << endl;
    Window w1(1024, 768, "Main App");
    Window w2(640, 480);
    Window w3;
    w1.show();
    w2.show();
    w3.show();

    cout << "\n--- Zadanie 3 ---" << endl;
    cout << "Start" << endl;
    {
        Buffer b(100);
    }
    cout << "End" << endl;

    cout << "\n--- Zadanie 5 & 6 ---" << endl;
    Manager mgr(2, "Anna Nowak", 15.5f);
    mgr.assignTask("Review budget", 1);
    mgr.display();
    
    cout << "\n--- Zadanie 7 & 8 ---" << endl;
    Employee* staff[2];
    staff[0] = new Employee(3, "Adam Cis");
    staff[1] = new Manager(4, "Ewa Polk", 10.0f);
    for (int i = 0; i < 2; i++) {
        staff[i]->display();
    }
    for (int i = 0; i < 2; i++) {
        delete staff[i];
    }

    cout << "\n--- Zadanie 7 (Szablony) ---" << endl;
    cout << znajdzWiekszy(5, 10) << endl;
    cout << znajdzWiekszy(3.14, 2.71) << endl;
    cout << znajdzWiekszy(string("abc"), string("def")) << endl;

    return 0;
}
