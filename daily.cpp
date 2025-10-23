#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <string>
#include <iomanip>

using namespace std;

struct Task {
    string title;
    string deadline;
    bool completed;
};

// Function to get current date/time as string
string getCurrentTime() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M", ltm);
    return string(buffer);
}

// Function to display all tasks
void showTasks(const vector<Task>& tasks) {
    cout << "\n===== 🗒️ Your To-Do List =====\n";
    if (tasks.empty()) {
        cout << "No tasks added yet!\n";
        return;
    }

    for (size_t i = 0; i < tasks.size(); ++i) {
        cout << setw(2) << i + 1 << ". " << tasks[i].title
             << " | Deadline: " << tasks[i].deadline
             << " | Status: " << (tasks[i].completed ? "✅ Done" : "❌ Pending") << endl;
    }
}

// Function to save tasks to file
void saveTasks(const vector<Task>& tasks, const string& filename) {
    ofstream out(filename);
    for (auto& t : tasks) {
        out << t.title << "|" << t.deadline << "|" << t.completed << "\n";
    }
    out.close();
}

// Function to load tasks from file
vector<Task> loadTasks(const string& filename) {
    vector<Task> tasks;
    ifstream in(filename);
    string line;
    while (getline(in, line)) {
        Task t;
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1 + 1);
        t.title = line.substr(0, p1);
        t.deadline = line.substr(p1 + 1, p2 - p1 - 1);
        t.completed = (line.substr(p2 + 1) == "1");
        tasks.push_back(t);
    }
    in.close();
    return tasks;
}

// Function to add a task
void addTask(vector<Task>& tasks) {
    Task t;
    cin.ignore();
    cout << "Enter task title: ";
    getline(cin, t.title);
    cout << "Enter deadline (e.g. 25-10-2025 17:00): ";
    getline(cin, t.deadline);
    t.completed = false;
    tasks.push_back(t);
    cout << "✅ Task added successfully!\n";
}

// Function to mark a task as done
void markDone(vector<Task>& tasks) {
    showTasks(tasks);
    cout << "Enter task number to mark as done: ";
    int n;
    cin >> n;
    if (n > 0 && n <= (int)tasks.size()) {
        tasks[n - 1].completed = true;
        cout << "🎯 Task marked as done!\n";
    } else {
        cout << "❌ Invalid task number.\n";
    }
}

int main() {
    vector<Task> tasks;
    string filename = "tasks.txt";
    tasks = loadTasks(filename);

    int choice;
    while (true) {
        cout << "\n==============================\n";
        cout << "🧠 SMART DAILY ASSISTANT\n";
        cout << "Current Time: " << getCurrentTime() << endl;
        cout << "1️⃣ Add Task\n";
        cout << "2️⃣ View Tasks\n";
        cout << "3️⃣ Mark Task as Done\n";
        cout << "4️⃣ Exit\n";
        cout << "==============================\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addTask(tasks); break;
            case 2: showTasks(tasks); break;
            case 3: markDone(tasks); break;
            case 4:
                saveTasks(tasks, filename);
                cout << "💾 Tasks saved! Goodbye!\n";
                return 0;
            default:
                cout << "❌ Invalid option. Try again.\n";
        }
        saveTasks(tasks, filename);
    }
}
