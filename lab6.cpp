#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <cstdio>
#include <algorithm>

struct Process {
    std::string name;
    int arrival_time;
    int service;
};
struct Algorithm {
    int num;
    int quantum = -1;// -1 means no quantum
};
struct Input {
    std::string type;
    std::vector<Process> processes;
    int numOfProcesses;
    int lastInstance;
};
struct Stats{
    std::vector<int> arrival;
    std::vector<int> finish;
    std::vector<int> service;
    std::vector<int> turnAround;
    std::vector<double> normTurn;
};
bool byService(Process a, Process b){
    return a.service < b.service;
}
int getFinish(char table[], int lastInstances){
    for(int i = lastInstances - 1; i >= 0; i--){
        if(table[i] == '*')
            return i + 1;
    }
    return -1;// if the process did not end (ill assume that this will never happen according to the test cases)
}
int getRow(Process process, std::vector<Process> processes){
    for(int i = 0; i < processes.size(); i++){
        if(processes[i].name == process.name){
            return i;
        }
    }
    return -1;//this should never happen
}
void trace(Input input, char* table, std::string algoName) {
    int T = input.lastInstance;
    int dashes = 6 + 2 * (T + 1);

    printf("%-6s", algoName.c_str());
    for (int t = 0; t <= T; t++) {
        printf("%d ", t % 10);
    }
    printf("\n");

    for (int i = 0; i < dashes; i++) {
        printf("-");
    }
    printf("\n");

    for (int i = 0; i < input.numOfProcesses; i++) {
        printf("%-6s", input.processes[i].name.c_str());
        for (int t = 0; t < T; t++) {
            printf("|%c", table[i * T + t]);
        }
        printf("| \n");
    }

    for (int i = 0; i < dashes; i++) {
        printf("-");
    }
    printf("\n\n");
}

void stats(Input input, char* table, std::string algoName){
    Stats stats;
    for(int i = 0; i < input.numOfProcesses; i++){//calculating all the information needed for stats table output
        stats.arrival.push_back(input.processes[i].arrival_time);
        stats.finish.push_back(getFinish(&table[i*input.lastInstance], input.lastInstance));
        stats.service.push_back(input.processes[i].service);
        stats.turnAround.push_back(stats.finish[i] - stats.arrival[i]);
        stats.normTurn.push_back((double)stats.turnAround[i]/stats.service[i]);//casting so that the value doesnt get rounded
  }
    double turnAroundSum = 0;
    double normTurnSum = 0;
    for(int i = 0; i < input.numOfProcesses; i++){//calculating averages
        turnAroundSum += stats.turnAround[i];
        normTurnSum += stats.normTurn[i];
    }
    double turnAroundMean = turnAroundSum / input.numOfProcesses;
    double normTurnMean = normTurnSum / input.numOfProcesses;
    printf("%s\n", algoName.c_str());

    printf("Process    |");
    for(int i = 0; i < input.numOfProcesses; i++){
        printf("  %s  |", input.processes[i].name.c_str());
    }
    printf("\n");

    printf("Arrival    |");
    for(int i = 0; i < input.numOfProcesses; i++){
        printf("%3d  |", stats.arrival[i]);
    }
    printf("\n");

    printf("Service    |");
    for(int i = 0; i < input.numOfProcesses; i++){
        printf("%3d  |", stats.service[i]);
    }
    printf(" Mean|\n");

    printf("Finish     |");
    for(int i = 0; i < input.numOfProcesses; i++){
        printf("%3d  |", stats.finish[i]);
    }
    printf("-----|\n");

    printf("Turnaround |");
    for(int i = 0; i < input.numOfProcesses; i++){
        printf("%3d  |", stats.turnAround[i]);
    }
    printf("%5.2f|\n", turnAroundMean);

    printf("NormTurn   |");
    for(int i = 0; i < input.numOfProcesses; i++){
        printf("%5.2f|", stats.normTurn[i]);
    }
    printf("%5.2f|\n\n", normTurnMean);
}
std::string fcfs(Input input,char* table){
    for(int i = 0; i < input.numOfProcesses; i++){
        int ticksRemaining = input.processes[i].service;
        for(int j = 0; j < input.lastInstance; j++){//to fill the process
            if(ticksRemaining == 0){
                break;
            }
            bool ready = false;
            bool canRun = false;
            if(input.processes[i].arrival_time <= j){
                canRun = true;
                for(int k = i - 1; k >= 0; k--){//checking if there are other processes running at that time
                    if(table[k*input.lastInstance + j] == ' '){
                       continue;
                    }
                    else{
                        ready = true;
                        canRun = false;
                    }
                }
            }
            if(ready){
                table[i*input.lastInstance + j] = '.';
            }
            else if(canRun){
                table[i*input.lastInstance + j] = '*';
                ticksRemaining--;
            }
        }
    }
    return "FCFS";
}

std::string rr(Input input,char* table, int quantum){
    std::queue<Process> readyProcesses;
    std::queue<int> ticksRemaining;

    int col = 0;
    int done = 0;
    int i = 0;
    Process currentProcess;
    int currentTicks = -1;//-1 means no procces was ready/running
   while(done < input.numOfProcesses && col < input.lastInstance){
        while (i < input.numOfProcesses)//adding ready processes to the queue
        {
            if(input.processes[i].arrival_time <= col){//checking if the process is ready
                readyProcesses.push(input.processes[i]);
                ticksRemaining.push(input.processes[i].service);
                i++;
            }
            else
                break;//we break out since the process are ordered ascendingly in the input
        }
        if(currentTicks == 0){//the process service is done so we done queue it again
            done++;
            currentTicks = -1;
        }
        else if(currentTicks != -1){//-1 means no procces was ready/running
            readyProcesses.push(currentProcess);
            ticksRemaining.push(currentTicks);
        }
        if(readyProcesses.empty()){
            col++;
            continue;
        }
        currentProcess = readyProcesses.front();
        currentTicks = ticksRemaining.front();
        readyProcesses.pop();
        ticksRemaining.pop();
        int j = 0;
        int row = getRow(currentProcess, input.processes); 
        while(j < quantum && col < input.lastInstance){//running the process with a max interval of quantum
            if(currentTicks == 0){
                break;
            }
            table[row * input.lastInstance + col] = '*';
                col++;
                j++;
                currentTicks--;
        }
        
        
    }
    for(int i = 0; i < input.numOfProcesses; i++){
        int finish = getFinish(&table[i*input.lastInstance], input.lastInstance);
        for(int j = 0; j < input.lastInstance && j < finish; j++){
            if(table[i*input.lastInstance + j] != '*' && input.processes[i].arrival_time <= j){
                table[i*input.lastInstance + j] = '.';
            }
        }
    }
    return "RR-" + std::to_string(quantum);
}
std::string spn(Input input,char* table){
    std::vector<Process> readyProcesses;
    int i = 0;
    int done = 0;
    int col = 0;
    while(done < input.numOfProcesses && col < input.lastInstance){//col < input.lastInstance is used incase not all processes finish within last instances intereval.
         while (i < input.numOfProcesses){//adding ready processes to the queue
        
            if(input.processes[i].arrival_time <= col){//checking if the process is ready
                readyProcesses.push_back(input.processes[i]);
                i++;
            }
            else {
                break;
            }
        }
            
        if(readyProcesses.empty()){
            col++;
            continue;
        }
        std::stable_sort(readyProcesses.begin(), readyProcesses.end(), byService);//sorting processes by service time to choose shortest first, using stable sort so if service is tied we take first arrival always.
        Process currentProcess = readyProcesses[0];
        readyProcesses.erase(readyProcesses.begin());//removing shortest element as it is about to run
        int row = getRow(currentProcess, input.processes);
        int j;
        for(j = 0; col < input.lastInstance && j < currentProcess.service; j++){
            table[row*input.lastInstance + col] = '*';
            col++;
        }  
    }
    for(int i = 0; i < input.numOfProcesses; i++){
        int finish = getFinish(&table[i*input.lastInstance], input.lastInstance);
        for(int j = 0; j < input.lastInstance && j < finish; j++){
            if(table[i*input.lastInstance + j] != '*' && input.processes[i].arrival_time <= j){
                table[i*input.lastInstance + j] = '.';
            }
        }
    }
    return "SPN";
}

std::string srt(Input input,char* table){
    std::vector<Process> readyProcesses;
    int i = 0;
    int done = 0;
    int col = 0;
    while(done < input.numOfProcesses && col < input.lastInstance){//col < input.lastInstance is used incase not all processes finish within last instances intereval.
       while (i < input.numOfProcesses){//adding ready processes to the queue
        
            if(input.processes[i].arrival_time <= col){//checking if the process is ready
                readyProcesses.push_back(input.processes[i]);
                i++;
            }
            else {
                break;
            }
        } 
        if(readyProcesses.empty()){
            col++;
            continue;
        }
        std::stable_sort(readyProcesses.begin(), readyProcesses.end(), byService);//sorting processes by service time to choose shortest first, using stable sort so if service is tied we take first arrival always.
        int row = getRow(readyProcesses[0], input.processes);
        table[row*input.lastInstance + col] = '*';
        col++;
        readyProcesses[0].service--;
        if(readyProcesses[0].service == 0){
            readyProcesses.erase(readyProcesses.begin());
            done++;
        }
    }
    for(int i = 0; i < input.numOfProcesses; i++){
        int finish = getFinish(&table[i*input.lastInstance], input.lastInstance);
        for(int j = 0; j < input.lastInstance && j < finish; j++){
            if(table[i*input.lastInstance + j] != '*' && input.processes[i].arrival_time <= j){
                table[i*input.lastInstance + j] = '.';
            }
        }
    }
    return "SRT";
}
std::string hrrn(Input input,char* table){
    std::vector<Process> readyProcesses;
    int i = 0;
    int done = 0;
    int col = 0;
    while(done < input.numOfProcesses && col < input.lastInstance){
        while (i < input.numOfProcesses){//adding ready processes to the queue
            if(input.processes[i].arrival_time <= col){//checking if the process is ready
                readyProcesses.push_back(input.processes[i]);
                i++;
            }
            else {
                break;
            }
        }
        if(readyProcesses.empty()){
            col++;
            continue;
        }
        int best = 0;
        double bestRatio = 0;
        for(int k = 0; k < readyProcesses.size(); k++){//finding the process with the highest response ratio, if tied we take first arrival
            int waiting = col - readyProcesses[k].arrival_time;
            double ratio = (double)(waiting + readyProcesses[k].service)/readyProcesses[k].service;
            if(ratio > bestRatio){
                bestRatio = ratio;
                best = k;
            }
        }
        Process currentProcess = readyProcesses[best];
        readyProcesses.erase(readyProcesses.begin() + best);//removing it as it is about to run
        int row = getRow(currentProcess, input.processes);
        for(int j = 0; col < input.lastInstance && j < currentProcess.service; j++){//no preemption so it runs till it finishes
            table[row*input.lastInstance + col] = '*';
            col++;
        }
        done++;
    }
    for(int i = 0; i < input.numOfProcesses; i++){
        int finish = getFinish(&table[i*input.lastInstance], input.lastInstance);
        for(int j = 0; j < input.lastInstance && j < finish; j++){
            if(table[i*input.lastInstance + j] != '*' && input.processes[i].arrival_time <= j){
                table[i*input.lastInstance + j] = '.';
            }
        }
    }
    return "HRRN";
}

std::string fb1(Input input,char* table){
    std::vector<std::queue<Process>> queues(input.lastInstance + 1);//queues[0] has the highest priority
    int i = 0;
    int done = 0;
    int col = 0;
    Process currentProcess;
    int currentLevel = -1;//-1 means no process was running
    while(done < input.numOfProcesses && col < input.lastInstance){
        while (i < input.numOfProcesses){//new processes always enter the first queue
            if(input.processes[i].arrival_time <= col){
                queues[0].push(input.processes[i]);
                i++;
            }
            else {
                break;
            }
        }
        if(currentLevel != -1){//returning the process that was running to the queues
            bool othersReady = false;
            for(int k = 0; k < queues.size(); k++){
                if(!queues[k].empty())
                    othersReady = true;
            }
            if(othersReady)
                queues[currentLevel + 1].push(currentProcess);
            else//it is the only process so it stays in the same queue
                queues[currentLevel].push(currentProcess);
        }
        int level = 0;
        while(level < input.lastInstance && queues[level].empty()){//finding the first queue that is not empty
            level++;
        }
        if(queues[level].empty()){//all queues are empty
            col++;
            continue;
        }
        currentProcess = queues[level].front();
        queues[level].pop();
        currentLevel = level;
        int row = getRow(currentProcess, input.processes);
        table[row*input.lastInstance + col] = '*';
        col++;
        currentProcess.service--;
        if(currentProcess.service == 0){//process is done so we dont queue it again
            done++;
            currentLevel = -1;
        }
    }
    for(int i = 0; i < input.numOfProcesses; i++){
        int finish = getFinish(&table[i*input.lastInstance], input.lastInstance);
        for(int j = 0; j < input.lastInstance && j < finish; j++){
            if(table[i*input.lastInstance + j] != '*' && input.processes[i].arrival_time <= j){
                table[i*input.lastInstance + j] = '.';
            }
        }
    }
    return "FB-1";
}

std::string fb2i(Input input,char* table){//same as fb1 but the quantum is doubled every level
    std::vector<std::queue<Process>> queues(input.lastInstance + 1);//queues[0] has the highest priority
    int i = 0;
    int done = 0;
    int col = 0;
    Process currentProcess;
    int currentLevel = -1;//-1 means no process was running
    while(done < input.numOfProcesses && col < input.lastInstance){
        while (i < input.numOfProcesses){//new processes always enter the first queue
            if(input.processes[i].arrival_time <= col){
                queues[0].push(input.processes[i]);
                i++;
            }
            else {
                break;
            }
        }
        if(currentLevel != -1){//returning the process that was running to the queues
            bool othersReady = false;
            for(int k = 0; k < queues.size(); k++){
                if(!queues[k].empty())
                    othersReady = true;
            }
            if(othersReady)
                queues[currentLevel + 1].push(currentProcess);
            else//it is the only process so it stays in the same queue
                queues[currentLevel].push(currentProcess);
        }
        int level = 0;
        while(level < input.lastInstance && queues[level].empty()){//finding the first queue that is not empty
            level++;
        }
        if(queues[level].empty()){//all queues are empty
            col++;
            continue;
        }
        currentProcess = queues[level].front();
        queues[level].pop();
        currentLevel = level;
        int quantum = 1;
        for(int k = 0; k < level; k++){//quantum = 2^level
            quantum = quantum * 2;
        }
        int row = getRow(currentProcess, input.processes);
        int j = 0;
        while(j < quantum && col < input.lastInstance){//running the process with a max interval of quantum
            if(currentProcess.service == 0){
                break;
            }
            table[row*input.lastInstance + col] = '*';
            col++;
            j++;
            currentProcess.service--;
        }
        if(currentProcess.service == 0){//process is done so we dont queue it again
            done++;
            currentLevel = -1;
        }
    }
    for(int i = 0; i < input.numOfProcesses; i++){
        int finish = getFinish(&table[i*input.lastInstance], input.lastInstance);
        for(int j = 0; j < input.lastInstance && j < finish; j++){
            if(table[i*input.lastInstance + j] != '*' && input.processes[i].arrival_time <= j){
                table[i*input.lastInstance + j] = '.';
            }
        }
    }
    return "FB-2i";
}

std::string aging(Input input,char* table, int quantum){//in aging the third value in the input is the priority so here service means priority
    std::vector<Process> readyProcesses;
    int i = 0;
    int col = 0;
    Process currentProcess;
    bool running = false;
    while(col < input.lastInstance){//processes dont have a service time so they keep running till the last instance
        while (i < input.numOfProcesses){//adding ready processes to the queue
            if(input.processes[i].arrival_time <= col){
                readyProcesses.push_back(input.processes[i]);
                i++;
            }
            else {
                break;
            }
        }
        for(int k = 0; k < readyProcesses.size(); k++){//increasing the priority of all the ready processes
            readyProcesses[k].service++;
        }
        if(running){//the current process goes back with its initial priority
            int row = getRow(currentProcess, input.processes);
            readyProcesses.push_back(input.processes[row]);
        }
        if(readyProcesses.empty()){
            col++;
            continue;
        }
        int best = 0;
        for(int k = 1; k < readyProcesses.size(); k++){//finding the highest priority, if tied we take the one that has been waiting longer
            if(readyProcesses[k].service > readyProcesses[best].service){
                best = k;
            }
        }
        currentProcess = readyProcesses[best];
        readyProcesses.erase(readyProcesses.begin() + best);
        running = true;
        int row = getRow(currentProcess, input.processes);
        for(int j = 0; j < quantum && col < input.lastInstance; j++){
            table[row*input.lastInstance + col] = '*';
            col++;
        }
    }
    for(int i = 0; i < input.numOfProcesses; i++){
        for(int j = input.processes[i].arrival_time; j < input.lastInstance; j++){//no finish here since the processes never end
            if(table[i*input.lastInstance + j] != '*'){
                table[i*input.lastInstance + j] = '.';
            }
        }
    }
    return "Aging";
}

int main() {
    std::vector<std::string> buffer;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r')//windows parsing could include '\r' at the end so we remove it
            line.pop_back();
        buffer.push_back(line);
    }
    Input input;
    std::vector<Algorithm> algorithms;
    input.type = buffer[0];
    input.lastInstance = std::stoi(buffer[2]);
    input.numOfProcesses = std::stoi(buffer[3]);
    line = buffer[1];
    for(int i = 0; line[i] != '\0'; i++){//reading algorithms and quantum if exists
        if(line[i] >= '0' && line[i] <= '9'){
            Algorithm algorithm;
            algorithm.num = line[i] - '0';
        if (i+1 < line.size() && line[i+1] == '-') {
            i += 2; 
            int q = 0;
            while (i < line.size() && line[i] >= '0' && line[i] <= '9') {
                q = q * 10 + (line[i] - '0');
                i++;
            }
            algorithm.quantum = q;
        }   
            algorithms.push_back(algorithm);
        }
        if (line[i] == '\0') {
            break;
        }
    }
    for(int i = 4; i < 4 + input.numOfProcesses; i++) {//reading processess with there start time and end time
        Process process;
        line = buffer[i];
        int j = 0;
        while (line[j] != ',') {
            process.name += line[j];
            j++;
        }
        j++;
        int arrival_time = 0;
        while (line[j] != ',') {
            arrival_time = arrival_time * 10 + (line[j] - '0');
            j++;
        }
        process.arrival_time = arrival_time;
        j++;
        int end_time = 0;
        while (line[j] != '\0') {
            end_time = end_time * 10 + (line[j] - '0');
            j++;
        }
        process.service = end_time;
        input.processes.push_back(process);
    }
 for(int k = 0; k < algorithms.size(); k++){
        char table[input.numOfProcesses][input.lastInstance];//trace table, will be used for both trace and stats.
    for(int i = 0; i < input.numOfProcesses; i++){//if there are multiple algorithms in the input
        for(int j = 0; j < input.lastInstance; j++){
            table[i][j] = ' ';//reseting the table after every algorithm
        }
    }
    std::string algoName;
    if (algorithms[k].num == 1) {//algorithms are ordered according to the lab pdf
        algoName = fcfs(input, &table[0][0]);
    } 
    else if (algorithms[k].num == 2) {
        algoName = rr(input, &table[0][0], algorithms[k].quantum);
    } 
    else if (algorithms[k].num == 3) {
        algoName = spn(input, &table[0][0]);
    } 
    else if (algorithms[k].num == 4) {
        algoName = srt(input, &table[0][0]);
    } 
    else if (algorithms[k].num == 5) {
        algoName = hrrn(input, &table[0][0]);
    } 
    else if (algorithms[k].num == 6) {
        algoName = fb1(input, &table[0][0]);
    } 
    else if (algorithms[k].num == 7) {
        algoName = fb2i(input, &table[0][0]);
    } 
    else if (algorithms[k].num == 8) {
        algoName = aging(input, &table[0][0], algorithms[k].quantum);
    }
    if(input.type == "trace") {
        trace(input, &table[0][0], algoName);
    } else if(input.type == "stats") {
        stats(input, &table[0][0], algoName);
    }
    }
    
    return 0;
}