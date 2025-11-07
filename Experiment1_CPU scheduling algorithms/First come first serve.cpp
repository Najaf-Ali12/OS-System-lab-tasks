#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

// Step 3: Define a structure to hold process information
struct Process {
    int id;           // Process ID
    int burstTime;    // CPU Burst Time (time needed for execution)
    int priority;     // Priority number (Lower number usually means Higher Priority)
    int waitingTime;  // Time the process waits in the ready queue
    int turnaroundTime; // Time from arrival to completion
};

// Comparator function for sorting (Step 4 & 6)
// Sorts processes in ascending order of priority (lowest number first)
bool comparePriority(const Process& a, const Process& b) {
    return a.priority < b.priority;
}

void calculatePriorityScheduling() {
    // Step 2: Accept the number of processes in the ready Queue
    int numProcesses;
    std::cout << "--- Non-Preemptive Priority Scheduling Simulation ---\n";
    std::cout << "Enter the number of processes: ";
    if (!(std::cin >> numProcesses) || numProcesses <= 0) {
        std::cerr << "Invalid number of processes. Exiting.\n";
        return;
    }

    std::vector<Process> processes(numProcesses);

    // Step 3: For each process in the ready Q, assign ID and accept CPU burst time and priority
    std::cout << "\nEnter Burst Time and Arrival Time for each process:\n";
    for (int i = 0; i < numProcesses; ++i) {
        processes[i].id = i + 1; // Assign Process ID
        
        // Input Burst Time
        std::cout << "P" << processes[i].id << " Burst Time (ms): ";
        if (!(std::cin >> processes[i].burstTime) || processes[i].burstTime <= 0) {
            std::cerr << "Invalid Burst Time. Exiting.\n";
            return;
        }

        // Input Priority
        std::cout << "P" << processes[i].id << "Arrival Time: ";
        if (!(std::cin >> processes[i].priority) || processes[i].priority < 0) {
            std::cerr << "Invalid Priority. Exiting.\n";
            return;
        }
    }
    // Step 4 & 6: Sort the ready queue according to the priority number.
    // Arrange the processes based on process priority (Lowest priority value first)
    std::sort(processes.begin(), processes.end(), comparePriority);
    
    // --- Calculation Initialization ---
    
    // Step 5: Set the waiting of the first process as '0'
    processes[0].waitingTime = 0;
    // Step 5: Set its burst time as its turnaround time (since waiting time is 0)
    processes[0].turnaroundTime = processes[0].burstTime;

    int totalWaitingTime = processes[0].waitingTime;
    int totalTurnaroundTime = processes[0].turnaroundTime;

    // --- Iterative Calculation ---
    
    // Step 7 & 8: For each remaining process, calculate waiting time and turnaround time
    for (int i = 1; i < numProcesses; ++i) {
        // Step 8a: Waiting time(n) = waiting time (n-1) + Burst time (n-1)
        // Note: Waiting time (n-1) + Burst time (n-1) is the completion time of the previous process
        processes[i].waitingTime = processes[i-1].waitingTime + processes[i-1].burstTime;
        
        // Step 8b: Turnaround time (n) = waiting time(n) + Burst time(n)
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;

        // Accumulate totals
        totalWaitingTime += processes[i].waitingTime;
        totalTurnaroundTime += processes[i].turnaroundTime;
    }

    // --- Print Results (Step 9) ---
    std::cout << "\n\n--- Execution Results (Sorted by Priority) ---\n";
    std::cout << std::setw(5) << "PID" 
              << std::setw(10) << "Priority" 
              << std::setw(15) << "Burst Time" 
              << std::setw(15) << "Waiting Time" 
              << std::setw(20) << "Turnaround Time" 
              << "\n";
    std::cout << "-------------------------------------------------------------------\n";

    for (const auto& p : processes) {
        std::cout << std::setw(5) << "P" + std::to_string(p.id) 
                  << std::setw(10) << p.priority 
                  << std::setw(15) << p.burstTime << " ms"
                  << std::setw(15) << p.waitingTime << " ms"
                  << std::setw(20) << p.turnaroundTime << " ms"
                  << "\n";
    }

    // Step 9c: Calculate Average waiting time
    double avgWaitingTime = (double)totalWaitingTime / numProcesses;
    
    // Step 9d: Calculate Average Turnaround time
    double avgTurnaroundTime = (double)totalTurnaroundTime / numProcesses;

    std::cout << "\n-------------------------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total Waiting Time: " << totalWaitingTime << " ms\n";
    std::cout << "Average Waiting Time: " << avgWaitingTime << " ms\n";
    std::cout << "Total Turnaround Time: " << totalTurnaroundTime << " ms\n";
    std::cout << "Average Turnaround Time: " << avgTurnaroundTime << " ms\n";
    std::cout << "-------------------------------------------------------------------\n";
    // Step 10: Stop
}

int main() {
    calculatePriorityScheduling();
    return 0;
}
