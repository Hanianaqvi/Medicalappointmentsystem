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

// ===== LEVEL-1 DSA: QUEUE =====
queue<string> appointmentQueue;

// ===== LEVEL-2 DSA: MIN HEAP (PRIORITY QUEUE) =====
struct Doctor {
    int id;
    string name;
    string specialization;
    int appointmentCount;

    bool operator>(const Doctor& other) const {
        return appointmentCount > other.appointmentCount;
    }
};

priority_queue<Doctor, vector<Doctor>, greater<Doctor>> doctorMinHeap;
vector<Doctor> allDoctors;

// ===== NEW: DOCTOR NETWORK GRAPH WITH DIJKSTRA =====
class DoctorNetworkGraph {
private:
    map<int, vector<pair<int, int>>> adjList; // doctorId -> {connectedDoctor, weight}
    map<int, string> doctorNames;
    map<int, string> specializations;

public:
    void addDoctor(int id, string name, string specialization) {
        doctorNames[id] = name;
        specializations[id] = specialization;
    }

    void addConnection(int doctor1, int doctor2, int weight) {
        adjList[doctor1].push_back({ doctor2, weight });
        adjList[doctor2].push_back({ doctor1, weight });
    }

    // Dijkstra's Algorithm - Find shortest path for doctor referrals
    pair<int, vector<int>> findShortestPath(int startDoctor, int endDoctor) {
        map<int, int> distance;
        map<int, int> previous;
        set<pair<int, int>> pq; // {distance, doctorId}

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

    // BFS - Find all doctors within certain distance/load range
    vector<int> findNearbyDoctors(int startDoctor, int maxDistance) {
        vector<int> reachable;
        map<int, bool> visited;
        queue<pair<int, int>> q; // {doctorId, currentDistance}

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

    // DFS - Detect referral cycles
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

    // Find optimal doctor using graph distance and load
    int findOptimalDoctor(int patientLocation, vector<int>& availableDoctors) {
        int optimalDoctor = -1;
        int minCost = INT_MAX;

        for (int doctorId : availableDoctors) {
            // Find doctor in allDoctors vector
            Doctor* doc = nullptr;
            for (auto& d : allDoctors) {
                if (d.id == doctorId) {
                    doc = &d;
                    break;
                }
            }

            if (doc != nullptr) {
                // Cost = distance + load factor
                auto pathResult = findShortestPath(patientLocation, doctorId);
                int distance = pathResult.first;
                int cost = distance + (doc->appointmentCount * 10); // Weight load heavily

                if (cost < minCost) {
                    minCost = cost;
                    optimalDoctor = doctorId;
                }
            }
        }

        return optimalDoctor;
    }

    void saveNetworkAnalysis(string filename) {
        ofstream outFile(filename);
        outFile << "=== DOCTOR NETWORK ANALYSIS ===\n\n";

        outFile << "Total Doctors: " << adjList.size() << "\n\n";

        for (auto& pair : adjList) {
            int doctorId = pair.first;
            outFile << "Doctor ID: " << doctorId
                << " | Name: " << doctorNames[doctorId]
                << " | Specialization: " << specializations[doctorId] << "\n";
            outFile << "Connected to " << pair.second.size() << " doctors:\n";
            for (auto& conn : pair.second) {
                outFile << "  -> Doctor " << conn.first
                    << " (weight: " << conn.second << ")\n";
            }
            outFile << "\n";
        }

        outFile << "Cycle Detection: " << (detectCycles() ? "CYCLES DETECTED" : "NO CYCLES") << "\n";
        outFile.close();
    }
};

DoctorNetworkGraph doctorGraph;

// ===== OPERATIONS =====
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

        // Add to network graph
        doctorGraph.addDoctor(d.id, d.name, d.specialization);
    }
    inFile.close();

    // Create sample network connections (weight = proximity/collaboration level)
    // You can modify these based on actual hospital layout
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
        // Get doctor with minimum load - O(log n)
        Doctor assignedDoctor = doctorMinHeap.top();
        doctorMinHeap.pop();

        assignedDoctor.appointmentCount++;
        doctorMinHeap.push(assignedDoctor);

        // Update in vector
        for (auto& doc : allDoctors) {
            if (doc.id == assignedDoctor.id) {
                doc.appointmentCount = assignedDoctor.appointmentCount;
                break;
            }
        }

        outFile << "SUCCESS\n";
        outFile << "Assigned Doctor:\n";
        outFile << assignedDoctor.id << ","
            << assignedDoctor.name << ","
            << assignedDoctor.specialization << ","
            << assignedDoctor.appointmentCount << "\n\n";

        // Use graph to find nearby alternative doctors
        vector<int> nearbyDoctors = doctorGraph.findNearbyDoctors(assignedDoctor.id, 3);
        if (nearbyDoctors.size() > 1) {
            outFile << "Alternative Nearby Doctors:\n";
            for (int docId : nearbyDoctors) {
                if (docId != assignedDoctor.id) {
                    for (const auto& doc : allDoctors) {
                        if (doc.id == docId) {
                            outFile << doc.id << "," << doc.name << ","
                                << doc.specialization << ","
                                << doc.appointmentCount << "\n";
                            break;
                        }
                    }
                }
            }
        }
    }
    else {
        outFile << "ERROR: No doctors available\n";
    }
    outFile.close();

    // Save updated doctor list
    ofstream docFile("../DataFiles/doctors.txt");
    for (const auto& doc : allDoctors) {
        docFile << doc.id << "," << doc.name << ","
            << doc.specialization << "," << doc.appointmentCount << "\n";
    }
    docFile.close();
}

void getDoctorLoadStatus() {
    ofstream outFile("../DataFiles/load_status.txt");

    priority_queue<Doctor, vector<Doctor>, greater<Doctor>> tempHeap = doctorMinHeap;

    outFile << "DOCTOR_LOAD_STATUS\n";
    while (!tempHeap.empty()) {
        Doctor d = tempHeap.top();
        tempHeap.pop();
        outFile << d.id << "," << d.name << ","
            << d.specialization << "," << d.appointmentCount << "\n";
    }
    outFile.close();
}

void getQueueStatus() {
    ofstream outFile("../DataFiles/queue_status.txt");
    outFile << "QUEUE_SIZE: " << appointmentQueue.size() << "\n";

    queue<string> tempQueue = appointmentQueue;
    while (!tempQueue.empty()) {
        outFile << tempQueue.front() << "\n";
        tempQueue.pop();
    }
    outFile.close();
}

void findOptimalReferral() {
    ifstream inFile("../DataFiles/referral_query.txt");
    int fromDoctor, toDoctor;
    inFile >> fromDoctor >> toDoctor;
    inFile.close();

    auto result = doctorGraph.findShortestPath(fromDoctor, toDoctor);

    ofstream outFile("../DataFiles/referral_path.txt");
    outFile << "=== OPTIMAL REFERRAL PATH ===\n";
    outFile << "From Doctor " << fromDoctor << " to Doctor " << toDoctor << "\n";
    outFile << "Shortest Distance: " << result.first << "\n";
    outFile << "Path: ";

    for (size_t i = 0; i < result.second.size(); i++) {
        outFile << result.second[i];
        if (i < result.second.size() - 1) outFile << " -> ";
    }
    outFile << "\n";
    outFile.close();
}

void analyzeNetwork() {
    doctorGraph.saveNetworkAnalysis("../DataFiles/doctor_network_analysis.txt");
}

void findOptimalDoctorAssignment() {
    ifstream inFile("../DataFiles/optimal_assignment_query.txt");
    int patientLocation;
    inFile >> patientLocation;
    inFile.close();

    // Get all doctors with reasonable load
    vector<int> availableDoctors;
    for (const auto& doc : allDoctors) {
        if (doc.appointmentCount < 10) { // Threshold
            availableDoctors.push_back(doc.id);
        }
    }

    int optimalDoctor = doctorGraph.findOptimalDoctor(patientLocation, availableDoctors);

    ofstream outFile("../DataFiles/optimal_assignment.txt");
    outFile << "OPTIMAL_DOCTOR_ASSIGNMENT\n";
    outFile << "Patient Location: " << patientLocation << "\n";

    if (optimalDoctor != -1) {
        for (const auto& doc : allDoctors) {
            if (doc.id == optimalDoctor) {
                outFile << "Optimal Doctor: " << doc.id << " - " << doc.name
                    << " (" << doc.specialization << ")\n";
                outFile << "Current Load: " << doc.appointmentCount << " appointments\n";
                break;
            }
        }
    }
    else {
        outFile << "No optimal doctor found\n";
    }
    outFile.close();
}

int main() {
    loadDoctors();

    ifstream commandFile("../DataFiles/load_command.txt");
    string command;
    getline(commandFile, command);
    commandFile.close();

    if (command == "ASSIGN_APPOINTMENT") {
        assignAppointment();
    }
    else if (command == "GET_LOAD_STATUS") {
        getDoctorLoadStatus();
    }
    else if (command == "GET_QUEUE_STATUS") {
        getQueueStatus();
    }
    else if (command == "FIND_REFERRAL_PATH") {
        findOptimalReferral();
    }
    else if (command == "ANALYZE_NETWORK") {
        analyzeNetwork();
    }
    else if (command == "FIND_OPTIMAL_DOCTOR") {
        findOptimalDoctorAssignment();
    }

    return 0;
}
