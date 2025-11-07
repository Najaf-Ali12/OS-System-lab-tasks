#include <iostream>
#include <vector>
#include <algorithm>

// Structure to represent a process
struct Process {
    int id;
    int burst_time;
    int priority;
    int waiting_time;
    int turnaround_time;
};

// Comparison function for sorting processes by priority (higher priority value first)
bool compareProcesses(const Process& a, const Process& b) {
    return a.priority > b.priority; // For higher priority value first
}

int main() {
    int num_processes;

    // Step 2: Accept the number of processes
    std::cout << "Enter the number of processes: ";
    std::cin >> num_processes;

    std::vector<Process> processes(num_processes);

    // Step 3: Accept CPU burst time and priority for each process
    for (int i = 0; i < num_processes; ++i) {
        processes[i].id = i + 1;
        std::cout << "Enter Burst Time for Process " << processes[i].id << ": ";
        std::cin >> processes[i].burst_time;
        std::cout << "Enter Priority for Process " << processes[i].id << ": ";
        std::cin >> processes[i].priority;
    }

    // Step 4 & 6: Sort the ready queue according to priority
    std::sort(processes.begin(), processes.end(), compareProcesses);

    // Step 5: Set waiting time and turnaround time for the first process
    processes[0].waiting_time = 0;
    processes[0].turnaround_time = processes[0].burst_time;

    // Step 8: Calculate waiting time and turnaround time for subsequent processes
    for (int i = 1; i < num_processes; ++i) {
        processes[i].waiting_time = processes[i - 1].waiting_time + processes[i - 1].burst_time;
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
    }

    // Step 9: Calculate average waiting time and average turnaround time
    float total_waiting_time = 0;
    float total_turnaround_time = 0;

    std::cout << "\nProcess ID\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n";
    for (int i = 0; i < num_processes; ++i) {
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
        std::cout << processes[i].id << "\t\t" << processes[i].burst_time << "\t\t"
                  << processes[i].priority << "\t\t" << processes[i].waiting_time << "\t\t"
                  << processes[i].turnaround_time << std::endl;
    }

    float average_waiting_time = total_waiting_time / num_processes;
    float average_turnaround_time = total_turnaround_time / num_processes;

    std::cout << "\nAverage Waiting Time: " << average_waiting_time << std::endl;
    std::cout << "Average Turnaround Time: " << average_turnaround_time << std::endl;

    return 0;
}