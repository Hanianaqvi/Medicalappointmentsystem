#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <vector>
#include <map>
#include <set>
#include <sstream>
#include <algorithm>
#include <climits>

using namespace std;

// ===========================================================
// LEVEL 1: APPOINTMENT REQUEST QUEUE (FIFO)
// ===========================================================
queue<string> appointmentQueue;


// ===========================================================
// LEVEL 2: DOCTOR LOAD MANAGEMENT (MIN HEAP)
// ===========================================================
struct Doctor {
    int id;
    string name;
    string specialization;
    int appointmentCount;

    // Comparison for min heap based on appointment load
    bool operator>(const Doctor& other) const {
        return appointmentCount > other.appointmentCount;
    }
};

priority_queue<Doctor, vector<Doctor>, greater<Doctor>> doctorMinHeap;
vector<Doctor> allDoctors;


// ===========================================================
// LEVEL 3: DOCTOR NETWORK GRAPH (DIJKSTRA + BFS + DFS)
// ===========================================================
class DoctorNetworkGraph {
private:
    map<int, vector<pair<int, int>>> adjList;   // doctorId -> {connectedDoctor, weight}
    map<int, string> doctorNames;
    map<int, string> specializations;

public:
    // Add doctor node
    void addDoctor(int id, string name, string specialization) {
        doctorNames[id] = name;
        specializations[id] = specialization;
    }

    // Add connection between doctors
    void addConnection(int doctor1, int doctor2, int weight) {
        adjList[doctor1].push_back({ doctor2, weight });
        adjList[doctor2].push_back({ doctor1, weight });
    }

    // Dijkstra Algorithm: shortest referral path
    pair<int, vector<int>> findShortestPath(int startDoctor, int endDoctor) {
        map<int, int> distance;
        map<int, int> previous;
        set<pair<int, int>> pq;

        for (auto& pair : adjList) {
            distance[pair.first] = INT_MAX;
        }

        distance[startDoctor] = 0;
        pq.insert({ 0, startDoctor });

        while (!pq.empty()) {
            int currentDoctor = pq.begin()->second;
            pq.erase(pq.begin());

            if (currentDoctor == endDoctor) break;

            for (auto& neighbor : adjList[currentDoctor]) {
                int nextDoctor = neighbor.first;
                int weight = neighbor.second;

                if (distance[currentDoctor] + weight < distance[nextDoctor]) {
                    pq.erase({ distance[nextDoctor], nextDoctor });
                    distance[nextDoctor] = distance[currentDoctor] + weight;
                    previous[nextDoctor] = currentDoctor;
                    pq.insert({ distance[nextDoctor], nextDoctor });
                }
            }
        }

        // Reconstruct path
        vector<int> path;
        if (distance[endDoctor] != INT_MAX) {
            int current = endDoctor;
            while (current != startDoctor && previous.find(current) != previous.end()) {
                path.push_back(current);
                current = previous[current];
            }
            path.push_back(startDoctor);
            reverse(path.begin(), path.end());
        }

        return { distance[endDoctor], path };
    }

    // BFS: find nearby doctors within range
    vector<int> findNearbyDoctors(int startDoctor, int maxDistance) {
        vector<int> reachable;
        map<int, bool> visited;
        queue<pair<int, int>> q;

        q.push({ startDoctor, 0 });
        visited[startDoctor] = true;

        while (!q.empty()) {
            int currentDoctor = q.front().first;
            int currentDist = q.front().second;
            q.pop();

            if (currentDist <= maxDistance) {
                reachable.push_back(currentDoctor);
            }

            for (auto& neighbor : adjList[currentDoctor]) {
                int nextDoctor = neighbor.first;
                int weight = neighbor.second;

                if (!visited[nextDoctor] && currentDist + weight <= maxDistance) {
                    visited[nextDoctor] = true;
                    q.push({ nextDoctor, currentDist + weight });
                }
            }
        }

        return reachable;
    }

    // DFS: cycle detection
    bool hasCycle(int doctor, map<int, bool>& visited, map<int, bool>& recStack) {
        visited[doctor] = true;
        recStack[doctor] = true;

        for (auto& neighbor : adjList[doctor]) {
            int nextDoctor = neighbor.first;

            if (!visited[nextDoctor]) {
                if (hasCycle(nextDoctor, visited, recStack))
                    return true;
            }
            else if (recStack[nextDoctor]) {
                return true;
            }
        }

        recStack[doctor] = false;
        return false;
    }

    bool detectCycles() {
        map<int, bool> visited, recStack;
        for (auto& pair : adjList) {
            if (!visited[pair.first]) {
                if (hasCycle(pair.first, visited, recStack))
                    return true;
            }
        }
        return false;
    }

    // Optimal doctor selection
    int findOptimalDoctor(int patientLocation, vector<int>& availableDoctors) {
        int optimalDoctor = -1;
        int minCost = INT_MAX;

        for (int doctorId : availableDoctors) {
            Doctor* doc = nullptr;

            for (auto& d : allDoctors) {
                if (d.id == doctorId) {
                    doc = &d;
                    break;
                }
            }

            if (doc != nullptr) {
                auto pathResult = findShortestPath(patientLocation, doctorId);
                int cost = pathResult.first + (doc->appointmentCount * 10);

                if (cost < minCost) {
                    minCost = cost;
                    optimalDoctor = doctorId;
                }
            }
        }

        return optimalDoctor;
    }

    // Save graph analysis
    void saveNetworkAnalysis(string filename) {
        ofstream outFile(filename);

        outFile << "=== DOCTOR NETWORK ANALYSIS ===\n\n";
        outFile << "Total Doctors: " << adjList.size() << "\n\n";

        for (auto& pair : adjList) {
            int doctorId = pair.first;
            outFile << "Doctor ID: " << doctorId
                    << " | Name: " << doctorNames[doctorId]
                    << " | Specialization: " << specializations[doctorId] << "\n";

            for (auto& conn : pair.second) {
                outFile << " -> Connected to Doctor " << conn.first
                        << " (weight: " << conn.second << ")\n";
            }
            outFile << "\n";
        }

        outFile << "Cycle Detection: "
                << (detectCycles() ? "CYCLES DETECTED" : "NO CYCLES") << "\n";

        outFile.close();
    }
};

DoctorNetworkGraph doctorGraph;


// ===========================================================
// OPERATIONS
// ===========================================================
void loadDoctors() {
    ifstream inFile("../DataFiles/doctors.txt");
    string line;

    while (getline(inFile, line)) {
        stringstream ss(line);
        Doctor d;
        string temp;

        getline(ss, temp, ','); d.id = stoi(temp);
        getline(ss, d.name, ',');
        getline(ss, d.specialization, ',');
        getline(ss, temp, ','); d.appointmentCount = stoi(temp);

        allDoctors.push_back(d);
        doctorMinHeap.push(d);
        doctorGraph.addDoctor(d.id, d.name, d.specialization);
    }
    inFile.close();

    if (allDoctors.size() >= 4) {
        doctorGraph.addConnection(allDoctors[0].id, allDoctors[1].id, 1);
        doctorGraph.addConnection(allDoctors[0].id, allDoctors[2].id, 2);
        doctorGraph.addConnection(allDoctors[1].id, allDoctors[2].id, 1);
        doctorGraph.addConnection(allDoctors[1].id, allDoctors[3].id, 3);
        doctorGraph.addConnection(allDoctors[2].id, allDoctors[3].id, 1);
    }
}

void assignAppointment() {
    ifstream inFile("../DataFiles/appointment_request.txt");
    string patientInfo;
    getline(inFile, patientInfo);
    inFile.close();

    appointmentQueue.push(patientInfo);

    ofstream outFile("../DataFiles/assignment_output.txt");

    if (!doctorMinHeap.empty()) {
        Doctor assignedDoctor = doctorMinHeap.top();
        doctorMinHeap.pop();

        assignedDoctor.appointmentCount++;
        doctorMinHeap.push(assignedDoctor);

        for (auto& doc : allDoctors) {
            if (doc.id == assignedDoctor.id) {
                doc.appointmentCount = assignedDoctor.appointmentCount;
                break;
            }
        }

        outFile << "SUCCESS\n";
        outFile << assignedDoctor.id << ","
                << assignedDoctor.name << ","
                << assignedDoctor.specialization << ","
                << assignedDoctor.appointmentCount << "\n";
    }
    else {
        outFile << "ERROR: No doctors available\n";
    }

    outFile.close();
}

void getDoctorLoadStatus() {
    ofstream outFile("../DataFiles/load_status.txt");

    priority_queue<Doctor, vector<Doctor>, greater<Doctor>> temp = doctorMinHeap;
    outFile << "DOCTOR_LOAD_STATUS\n";

    while (!temp.empty()) {
        Doctor d = temp.top();
        temp.pop();
        outFile << d.id << "," << d.name << ","
                << d.specialization << "," << d.appointmentCount << "\n";
    }
    outFile.close();
}

int main() {
    loadDoctors();

    ifstream cmd("../DataFiles/load_command.txt");
    string command;
    getline(cmd, command);
    cmd.close();

    if (command == "ASSIGN_APPOINTMENT") assignAppointment();
    else if (command == "GET_LOAD_STATUS") getDoctorLoadStatus();

    return 0;
}
