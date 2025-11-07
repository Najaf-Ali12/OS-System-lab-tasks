#include <iostream>
#include <vector>
#include <queue>
#include <numeric> // For std::accumulate

// the shortest questions in last of the lab will be asked in viva so prepare for viva from those questions last of each lab

struct Process {
    int id;
    int burstTime;
    int remainingBurstTime;
    int waitingTime;
    int turnaroundTime;
    int completionTime;
};

int main() {
    int numProcesses;
    int timeQuantum;

    std::cout << "Enter the number of processes: ";
    std::cin >> numProcesses;

    std::cout << "Enter the time quantum (time slice): ";
    std::cin >> timeQuantum;

    std::vector<Process> processes(numProcesses);
    for (int i = 0; i < numProcesses; ++i) {
        processes[i].id = i + 1;
        std::cout << "Enter burst time for Process " << processes[i].id << ": ";
        std::cin >> processes[i].burstTime;
        processes[i].remainingBurstTime = processes[i].burstTime;
        processes[i].waitingTime = 0;
        processes[i].turnaroundTime = 0;
        processes[i].completionTime = 0;
    }

    std::queue<int> readyQueue; // Stores process indices
    for (int i = 0; i < numProcesses; ++i) {
        readyQueue.push(i);
    }

    int currentTime = 0;
    int completedProcesses = 0;

    while (completedProcesses < numProcesses) {

        int currentProcessIndex = readyQueue.front();
        readyQueue.pop();

        Process& p = processes[currentProcessIndex];

        if (p.remainingBurstTime > 0) {
            int executionTime = std::min(p.remainingBurstTime, timeQuantum);

            // Calculate waiting time for the current execution slice
            // This is the time the process waited from its last preemption/arrival until now
            p.waitingTime += currentTime - p.completionTime; // p.completionTime stores the time it last finished or arrived (0 initially)

            currentTime += executionTime;
            p.remainingBurstTime -= executionTime;

            if (p.remainingBurstTime == 0) {
                p.completionTime = currentTime;
                p.turnaroundTime = p.completionTime - 0; // Assuming arrival time is 0 for all
                completedProcesses++;
            } else {
                p.completionTime = currentTime; // Update last time it was running
                readyQueue.push(currentProcessIndex); // Put back in ready queue
            }
        }
    }

    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;

    std::cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for (const auto& p : processes) {
        totalWaitingTime += p.waitingTime;
        totalTurnaroundTime += p.turnaroundTime;
        std::cout << p.id << "\t\t" << p.burstTime << "\t\t" << p.waitingTime << "\t\t" << p.turnaroundTime << "\n";
    }

    double averageWaitingTime = totalWaitingTime / numProcesses;
    double averageTurnaroundTime = totalTurnaroundTime / numProcesses;

    std::cout << "\nAverage Waiting Time: " << averageWaitingTime << std::endl;
    std::cout << "Average Turnaround Time: " << averageTurnaroundTime << std::endl;

    return 0;
}