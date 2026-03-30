#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

struct Task {
    string title;
    string priority;
    bool completed;
};

vector<Task> tasks;

void pauseProgram() {
    cout << "Press Enter to continue...";
    cin.ignore(10000, '\n');
    cin.get();
}

void viewTasksWithoutPause() {
    cout << "\n==== Tasks ====\n";
    if (tasks.empty()) {
        cout << "No tasks available.\n";
    }
    else {
        for (int i = 0; i < tasks.size(); i++) {
            cout << i + 1 << ". "
                << (tasks[i].completed ? "[Done] " : "[Pending] ")
                << tasks[i].title
                << " - Priority: " << tasks[i].priority << endl;
        }
    }
}

void addTask() {
    Task t;
    cin.ignore(10000, '\n');

    cout << "Enter task: ";
    std::getline(cin, t.title);

    cout << "Enter priority (Low/Medium/High): ";
    std::getline(cin, t.priority);

    if (t.priority.empty()) {
        t.priority = "Low";
    }

    t.completed = false;
    tasks.push_back(t);

    cout << "Task added successfully.\n";
    pauseProgram();
}

void viewTasks() {
    viewTasksWithoutPause();
    pauseProgram();
}

void markComplete() {
    viewTasksWithoutPause();

    if (tasks.empty()) {
        pauseProgram();
        return;
    }

    cout << "Enter task number: ";
    int num;
    cin >> num;

    if (num > 0 && num <= tasks.size()) {
        tasks[num - 1].completed = true;
        cout << "Task marked as complete.\n";
    }
    else {
        cout << "Invalid task number.\n";
    }

    pauseProgram();
}

void deleteTask() {
    viewTasksWithoutPause();

    if (tasks.empty()) {
        pauseProgram();
        return;
    }

    cout << "Enter task number: ";
    int num;
    cin >> num;

    if (num > 0 && num <= tasks.size()) {
        tasks.erase(tasks.begin() + num - 1);
        cout << "Task deleted successfully.\n";
    }
    else {
        cout << "Invalid task number.\n";
    }

    pauseProgram();
}

void saveTasks() {
    ofstream file("tasks.txt");

    for (int i = 0; i < tasks.size(); i++) {
        file << tasks[i].title << "|" << tasks[i].priority << "|" << tasks[i].completed << endl;
    }

    file.close();
    cout << "Tasks saved successfully.\n";
    pauseProgram();
}

void loadTasks() {
    ifstream file("tasks.txt");
    tasks.clear();

    string line;
    while (std::getline(file, line)) {
        Task t;
        size_t p1 = line.find("|");
        size_t p2 = line.rfind("|");

        if (p1 != string::npos && p2 != string::npos && p1 != p2) {
            t.title = line.substr(0, p1);
            t.priority = line.substr(p1 + 1, p2 - p1 - 1);
            t.completed = std::stoi(line.substr(p2 + 1));
            tasks.push_back(t);
        }
    }

    file.close();
    cout << "Tasks loaded successfully.\n";
    pauseProgram();
}

int main() {
    int choice;

    while (true) {
        system("cls");

        cout << "==== Task Manager ====\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Mark Complete\n";
        cout << "4. Delete Task\n";
        cout << "5. Save Tasks\n";
        cout << "6. Load Tasks\n";
        cout << "7. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addTask();
            break;
        case 2:
            viewTasks();
            break;
        case 3:
            markComplete();
            break;
        case 4:
            deleteTask();
            break;
        case 5:
            saveTasks();
            break;
        case 6:
            loadTasks();
            break;
        case 7:
            return 0;
        default:
            cout << "Invalid choice.\n";
            pauseProgram();
        }
    }
}