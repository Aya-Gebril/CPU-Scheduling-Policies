#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <queue>
#include <deque>
#include <iomanip>
using namespace std;

struct Process
{
    char name;
    int arrivalTime;
    int serviceTime;
    int priority;
};
struct Algorithm
{
    int id;
    int quantum;
};

vector<string> split(const string &input, char delimiter)
{
    vector<string> result;
    stringstream ss(input);
    string token;
    while (getline(ss, token, delimiter))
    {
        result.resize(result.size() + 1);
        result[result.size() - 1] = token;
    }
    return result;
}
void parseAlgorithm(const string &token, Algorithm &alg)
{
    vector<string> parts = split(token, '-');
    alg.id = stoi(parts[0]);
    alg.quantum = 0;
    if (parts.size() == 2)
    {
        alg.quantum = stoi(parts[1]);
    }
}
Process parseProcess(const string &line, bool isAging)
{
    vector<string> parts = split(line, ',');
    Process p;
    p.name = parts[0][0];
    p.arrivalTime = stoi(parts[1]);
    if (isAging)
    {
        p.serviceTime = 0;
        p.priority = stoi(parts[2]);
    }
    else
    {
        p.serviceTime = stoi(parts[2]);
        p.priority = 0;
    }
    return p;
}

vector<Process> Processes;
vector<string> result;
int lastInstant;

// First Come First Served (FCFS)
// Executes processes in their arrival order.
// Each process runs until it finishes.
void FCFS()
{
    int n = Processes.size();
    result = vector<string>(n, string(lastInstant, ' '));
    vector<bool> completed(n, false);
    int currentTime = 0;

    while (currentTime < lastInstant)
    {
        int selected = -1;
        // to find first arrived process has not finished.
        for (int i = 0; i < n; i++)
        {
            if (!completed[i] && Processes[i].arrivalTime <= currentTime)
            {
                selected = i;
                break;
            }
        }
        if (selected == -1)
        {
            currentTime++;
            continue;
        }
        int finishTime = currentTime + Processes[selected].serviceTime;
        while (currentTime < finishTime && currentTime < lastInstant)
        {
            result[selected][currentTime] = '*';
            for (int i = 0; i < n; i++)
            {
                if (i != selected &&
                    !completed[i] &&
                    Processes[i].arrivalTime <= currentTime)
                {
                    result[i][currentTime] = '.';
                }
            }
            currentTime++;
        }
        if (currentTime == finishTime)
        {
            completed[selected] = true;
        }
    }
}

// Round Robin (RR)
// Each process gets a fixed time quantum.
// If it doesn't finish, it is placed at the end of the ready queue.
void RR(int quantum)
{
    int n = Processes.size();
    result = vector<string>(n, string(lastInstant, ' '));
    vector<bool> added(n, false);
    vector<int> remaining(n);
    vector<int> readyQueue(lastInstant * (n + 1) + n + 1);
    for (int i = 0; i < n; i++)
    {
        remaining[i] = Processes[i].serviceTime;
    }
    int front = 0, back = 0, currentTime = 0, ncompleted = 0;
    while (currentTime < lastInstant && ncompleted < n)
    {
        for (int i = 0; i < n; i++)
        {
            if (!added[i] && Processes[i].arrivalTime <= currentTime)
            {
                readyQueue[back] = i;
                back++;
                added[i] = true;
            }
        }
        if (front == back)
        {
            currentTime++;
            continue;
        }
        int select = readyQueue[front];
        front++;
        int timeSpent = 0;
        while (timeSpent < quantum && remaining[select] > 0 && currentTime < lastInstant)
        {
            result[select][currentTime] = '*';
            for (int i = 0; i < n; i++)
            {
                if (i != select && added[i] && remaining[i] > 0)
                {
                    result[i][currentTime] = '.';
                }
            }
            remaining[select]--;
            currentTime++;
            timeSpent++;
            for (int i = 0; i < n; i++)
            {
                if (!added[i] && Processes[i].arrivalTime <= currentTime)
                {
                    readyQueue[back] = i;
                    back++;
                    added[i] = true;
                }
            }
        }
        if (remaining[select] == 0)
        {
            ncompleted++;
        }
        else
        {
            readyQueue[back] = select;
            back++;
        }
    }
}

// Shortest Process Next (SPN)
// Selects the arrived process with the shortest service time.
// The selected process runs until completion.
void SPN()
{
    int n = Processes.size();
    result = vector<string>(n, string(lastInstant, ' '));
    vector<bool> completed(n, false);
    int currentTime = 0;
    while (currentTime < lastInstant)
    {
        int exist = -1;

        for (int i = 0; i < n; i++)
        {
            if (!completed[i] && Processes[i].arrivalTime <= currentTime)
            {
                if (exist == -1 || Processes[i].serviceTime < Processes[exist].serviceTime)
                {
                    exist = i;
                }
            }
        }
        if (exist == -1)
        {
            currentTime++;
            continue;
        }
        int finishTime = currentTime + Processes[exist].serviceTime;
        while (currentTime < finishTime && currentTime < lastInstant)
        {
            result[exist][currentTime] = '*';
            for (int i = 0; i < n; i++)
            {
                if (i != exist && !completed[i] && Processes[i].arrivalTime <= currentTime)
                {
                    result[i][currentTime] = '.';
                }
            }
            currentTime++;
        }
        if (currentTime == finishTime)
        {
            completed[exist] = true;
        }
    }
}

// Shortest Remaining Time (SRT)
// Selects the arrived process with the smallest remaining service time.
// The scheduler can preempt the running process at every time unit.
void SRT()
{
    int n = Processes.size();
    result = vector<string>(n, string(lastInstant, ' '));
    vector<int> remaining(n);
    for (int i = 0; i < n; i++)
    {
        remaining[i] = Processes[i].serviceTime;
    }
    int currentTime = 0;
    while (currentTime < lastInstant)
    {
        int selected = -1;
        for (int i = 0; i < n; i++)
        {
            if (Processes[i].arrivalTime <= currentTime &&
                remaining[i] > 0)
            {
                if (selected == -1 ||
                    remaining[i] < remaining[selected])
                {
                    selected = i;
                }
            }
        }

        if (selected == -1)
        {
            currentTime++;
            continue;
        }

        result[selected][currentTime] = '*';
        for (int i = 0; i < n; i++)
        {
            if (i != selected &&
                Processes[i].arrivalTime <= currentTime &&
                remaining[i] > 0)
            {
                result[i][currentTime] = '.';
            }
        }
        remaining[selected]--;
        currentTime++;
    }
}

// Highest Response Ratio Next (HRRN)
// Selects the process with the highest response ratio: (Waiting Time + Service Time) / Service Time.
void HRRN()
{
    int n = Processes.size();
    result = vector<string>(n, string(lastInstant, ' '));
    vector<bool> completed(n, false);
    int currentTime = 0;

    while (currentTime < lastInstant)
    {
        int selected = -1;
        double highestRatio = -1;

        for (int i = 0; i < n; i++)
        {
            if (!completed[i] &&
                Processes[i].arrivalTime <= currentTime)
            {
                int waitingTime =
                    currentTime - Processes[i].arrivalTime;

                double ratio =
                    (double)(waitingTime + Processes[i].serviceTime) / Processes[i].serviceTime;

                if (selected == -1 || ratio > highestRatio)
                {
                    highestRatio = ratio;
                    selected = i;
                }
            }
        }
        if (selected == -1)
        {
            currentTime++;
            continue;
        }
        int finishTime = currentTime + Processes[selected].serviceTime;

        while (currentTime < finishTime &&
               currentTime < lastInstant)
        {
            result[selected][currentTime] = '*';

            for (int i = 0; i < n; i++)
            {
                if (i != selected &&
                    !completed[i] &&
                    Processes[i].arrivalTime <= currentTime)
                {
                    result[i][currentTime] = '.';
                }
            }

            currentTime++;
        }
        if (currentTime == finishTime)
        {
            completed[selected] = true;
        }
    }
}

// Feedback Scheduling with a time quantum of 1.
// Processes move to lower-priority queues after being preempted.
void FB1()
{
    int n = Processes.size();
    result = vector<string>(n, string(lastInstant, ' '));
    vector<int> remaining(n);
    vector<int> level(n, 0);
    vector<bool> added(n, false);
    vector<queue<int>> queues(lastInstant + 1);

    for (int i = 0; i < n; i++)
    {
        remaining[i] = Processes[i].serviceTime;
    }
    int currentTime = 0;
    int completed = 0;
    int running = -1;

    while (currentTime < lastInstant && completed < n)
    {
        for (int i = 0; i < n; i++)
        {
            if (!added[i] &&
                Processes[i].arrivalTime <= currentTime)
            {
                queues[0].push(i);
                added[i] = true;
            }
        }
        bool readyProcess = false;

        for (int i = 0; i < (int)queues.size(); i++)
        {
            if (!queues[i].empty())
            {
                readyProcess = true;
                break;
            }
        }

        if (running != -1 && readyProcess)
        {
            level[running]++;
            queues[level[running]].push(running);
            running = -1;
        }

        if (running == -1)
        {
            for (int i = 0; i < (int)queues.size(); i++)
            {
                if (!queues[i].empty())
                {
                    running = queues[i].front();
                    queues[i].pop();
                    break;
                }
            }
        }

        if (running == -1)
        {
            currentTime++;
            continue;
        }
        result[running][currentTime] = '*';

        for (int i = 0; i < n; i++)
        {
            if (i != running &&
                added[i] &&
                remaining[i] > 0)
            {
                result[i][currentTime] = '.';
            }
        }
        remaining[running]--;
        currentTime++;

        if (remaining[running] == 0)
        {
            completed++;
            running = -1;
        }
    }
}

// Feedback Scheduling with exponentially increasing time quanta.
// A process receives a quantum of 2^level before being moved to a lower queue.
void FB2i()
{
    int n = Processes.size();
    result = vector<string>(n, string(lastInstant, ' '));

    vector<bool> added(n, false);
    vector<int> remaining(n);
    vector<int> level(n, 0);
    vector<int> timeSpent(n, 0);

    vector<deque<int>> queues(lastInstant + 1);

    int currentTime = 0;
    int ncompleted = 0;
    int running = -1;
    int pending = -1;

    for (int i = 0; i < n; i++)
    {
        remaining[i] = Processes[i].serviceTime;
    }

    while (currentTime < lastInstant && ncompleted < n)
    {

        for (int i = 0; i < n; i++)
        {
            if (!added[i] &&
                Processes[i].arrivalTime <= currentTime)
            {
                queues[0].push_back(i);
                added[i] = true;
            }
        }
        if (pending != -1)
        {
            bool othersWaiting = false;
            for (int i = 0; i < (int)queues.size(); i++)
            {
                if (!queues[i].empty())
                {
                    othersWaiting = true;
                    break;
                }
            }
            if (othersWaiting)
                level[pending]++;
            timeSpent[pending] = 0;
            queues[level[pending]].push_back(pending);
            pending = -1;
        }
        if (running == -1)
        {
            for (int i = 0; i < (int)queues.size(); i++)
            {
                if (!queues[i].empty())
                {
                    running = queues[i].front();
                    queues[i].pop_front();
                    break;
                }
            }
        }

        if (running == -1)
        {
            currentTime++;
            continue;
        }

        result[running][currentTime] = '*';

        for (int i = 0; i < n; i++)
        {
            if (i != running &&
                added[i] &&
                remaining[i] > 0)
            {
                result[i][currentTime] = '.';
            }
        }

        remaining[running]--;
        currentTime++;
        timeSpent[running]++;

        if (remaining[running] == 0)
        {
            ncompleted++;
            running = -1;
        }
        else if (timeSpent[running] == (1 << level[running]))
        {
            pending = running;
            running = -1;
        }
    }
}

// Aging Scheduling
// Increases the priority of waiting processes to prevent starvation.
// The process with the highest current priority is selected.
void Aging(int quantum)
{
    int n = Processes.size();
    result = vector<string>(n, string(lastInstant, ' '));

    vector<int> currentPriority(n);
    vector<int> readyOrder(n, 0);
    vector<bool> added(n, false);
    int orderCount = 0;

    for (int i = 0; i < n; i++)
        currentPriority[i] = Processes[i].priority;

    int currentTime = 0;
    int previous = -1;

    while (currentTime < lastInstant)
    {
        for (int i = 0; i < n; i++)
        {
            if (!added[i] && Processes[i].arrivalTime <= currentTime)
            {
                added[i] = true;
                readyOrder[i] = orderCount++;
            }
        }

        if (previous != -1)
            currentPriority[previous] = Processes[previous].priority;

        for (int i = 0; i < n; i++)
        {
            if (added[i] && i != previous)
                currentPriority[i]++;
        }

        int select = -1;
        for (int i = 0; i < n; i++)
        {
            if (added[i] &&
                (select == -1 ||
                 currentPriority[i] > currentPriority[select] ||
                 (currentPriority[i] == currentPriority[select] &&
                  readyOrder[i] < readyOrder[select])))
                select = i;
        }

        if (select == -1)
        {
            currentTime++;
            continue;
        }

        int timeSpent = 0;
        while (timeSpent < quantum && currentTime < lastInstant)
        {
            for (int i = 0; i < n; i++)
            {
                if (!added[i] && Processes[i].arrivalTime <= currentTime)
                {
                    added[i] = true;
                    readyOrder[i] = orderCount++;
                    currentPriority[i]++; // arrived mid-quantum: ages one extra step
                }
            }

            result[select][currentTime] = '*';
            for (int i = 0; i < n; i++)
            {
                if (i != select && added[i])
                    result[i][currentTime] = '.';
            }
            currentTime++;
            timeSpent++;
        }
        readyOrder[select] = orderCount++;
        previous = select;
    }
}

/////////// to organize output as we want
void printResult(string mode, Algorithm algo)
{
    if (mode == "trace")
    {
        string algoName;
        switch (algo.id)
        {
        case 1:
            algoName = "FCFS";
            break;
        case 2:
            algoName = "RR-" + to_string(algo.quantum);
            break;
        case 3:
            algoName = "SPN";
            break;
        case 4:
            algoName = "SRT";
            break;
        case 5:
            algoName = "HRRN";
            break;
        case 6:
            algoName = "FB-1";
            break;
        case 7:
            algoName = "FB-2i";
            break;
        case 8:
            algoName = "Aging";
            break;
        }
        cout << algoName;
        for (int i = algoName.length(); i < 6; i++)
            cout << " ";
        for (int j = 0; j <= lastInstant; j++)
            cout << j % 10 << " ";
        cout << endl;
        for (int j = 0; j < 2 * lastInstant + 8; j++)
            cout << "-";
        cout << endl;
        for (int i = 0; i < (int)Processes.size(); i++)
        {
            cout << Processes[i].name << "     ";

            for (int j = 0; j < lastInstant; j++)
                cout << "|" << result[i][j];

            cout << "| " << endl;
        }
        for (int j = 0; j < 2 * lastInstant + 8; j++)
            cout << "-";

        cout << endl;
        cout << endl;
    }

    // lw mode stats

    else if (mode == "stats")
    {
        int n = Processes.size();
        vector<int> finish(n);
        vector<int> turnaround(n);
        vector<double> normTurn(n);
        double meanTurnaround = 0.0;
        double meanNormTurn = 0.0;
        string algoName;
        switch (algo.id)
        {
        case 1:
            algoName = "FCFS";
            break;
        case 2:
            algoName = "RR-" + to_string(algo.quantum);
            break;
        case 3:
            algoName = "SPN";
            break;
        case 4:
            algoName = "SRT";
            break;
        case 5:
            algoName = "HRRN";
            break;
        case 6:
            algoName = "FB-1";
            break;
        case 7:
            algoName = "FB-2i";
            break;
        case 8:
            algoName = "Aging";
            break;
        }
        for (int i = 0; i < n; i++)
        {
            finish[i] = 0;
            for (int j = 0; j < lastInstant; j++)
            {
                if (result[i][j] == '*')
                    finish[i] = j + 1;
            }
            turnaround[i] = finish[i] - Processes[i].arrivalTime;
            normTurn[i] = (double)turnaround[i] / Processes[i].serviceTime;
            meanTurnaround += turnaround[i];
            meanNormTurn += normTurn[i];
        }
        meanTurnaround /= n;
        meanNormTurn /= n;
        cout << algoName << endl;
        cout << "Process    |";
        for (int i = 0; i < n; i++)
            cout << "  " << Processes[i].name << "  |";
        cout << endl;
        cout << "Arrival    |";
        for (int i = 0; i < n; i++)
            cout << setw(3) << Processes[i].arrivalTime << "  |";
        cout << endl;
        cout << "Service    |";
        for (int i = 0; i < n; i++)
            cout << setw(3) << Processes[i].serviceTime << "  |";
        cout << " Mean|" << endl;
        cout << "Finish     |";
        for (int i = 0; i < n; i++)
            cout << setw(3) << finish[i] << "  |";
        cout << "-----|" << endl;
        cout << "Turnaround |";
        for (int i = 0; i < n; i++)
            cout << setw(3) << turnaround[i] << "  |";
        cout << fixed << setprecision(2) << setw(5)
             << meanTurnaround << "|" << endl;
        cout << "NormTurn   |";
        for (int i = 0; i < n; i++)
        {
            if (i == 0)
                cout << " " << fixed << setprecision(2)
                     << normTurn[i] << "|";
            else
                cout << " " << fixed << setprecision(2)
                     << normTurn[i] << "|";
        }
        cout << " " << fixed << setprecision(2)
             << meanNormTurn << "|" << endl;
        cout << endl;
    }
}
int main()
{
    string mode;
    string algorithmLine;
    int numberOfProcesses;
    getline(cin, mode);
    getline(cin, algorithmLine);
    vector<string> algorithmTokens = split(algorithmLine, ',');
    vector<Algorithm> algorithms(algorithmTokens.size());
    for (int i = 0; i < (int)algorithmTokens.size(); i++)
    {
        parseAlgorithm(algorithmTokens[i], algorithms[i]);
    }
    cin >> lastInstant;
    cin >> numberOfProcesses;
    cin.ignore();
    bool isAging = (algorithms[0].id == 8);
    Processes.resize(numberOfProcesses);
    for (int i = 0; i < numberOfProcesses; i++)
    {
        string line;
        getline(cin, line);
        Processes[i] = parseProcess(line, isAging);
    }
    for (int i = 0; i < (int)algorithms.size(); i++)
    {
        switch (algorithms[i].id)
        {
        case 1:
            FCFS();
            break;
        case 2:
            RR(algorithms[i].quantum);
            break;
        case 3:
            SPN();
            break;
        case 4:
            SRT();
            break;
        case 5:
            HRRN();
            break;
        case 6:
            FB1();
            break;

        case 7:
            FB2i();
            break;
        case 8:
            Aging(algorithms[i].quantum);
            break;
        default:
            cout << "Algorithm not found." << endl;
            return 0;
        }
        printResult(mode, algorithms[i]);
    }
    return 0;
}