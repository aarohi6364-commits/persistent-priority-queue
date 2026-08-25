#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <stdexcept>
using namespace std;

struct Element {
    int id;
    int priority;
    string value;
};

class PersistentPriorityQueue {
    private:
        vector<Element> minHeap;
        vector<Element> maxHeap;

        unordered_map<int, int> minIndex;
        unordered_map<int, int> maxIndex;

        const string FILE_NAME = "data.txt";

        void swapMin(int i, int j) {
            swap(minHeap[i], minHeap[j]);

            minIndex[minHeap[i].id] = i;
            minIndex[minHeap[j].id] = j;
        }

        void minHeapifyUp(int index){
            while(index > 0){
                int parent = (index-1)/2;

                if(minHeap[parent].priority <= minHeap[index].priority)
                    break;

                swapMin(parent, index);
                index = parent;
            }
        }

        void minHeapifyDown(int index) {
            int n = minHeap.size();

            while(true){
                int smallest = index;
                int left = 2 * index + 1;
                int right = 2 * index + 2;

                if(left < n && minHeap[left].priority < minHeap[smallest].priority){
                    smallest = left;
                }

                if(right < n && minHeap[right].priority < minHeap[smallest].priority){
                    smallest = right;
                }

                if(smallest == index) break;

                swapMin(index, smallest);
                index = smallest;
            }
        }

        void swapMax(int i, int j){
            swap(maxHeap[i], maxHeap[j]);

            maxIndex[maxHeap[i].id] = i;
            maxIndex[maxHeap[j].id] = j;
        }

        void maxHeapifyUp(int index){
            while (index > 0) {
                int parent = (index - 1) / 2;

                if (maxHeap[parent].priority >= maxHeap[index].priority)
                    break;

                swapMax(parent, index);
                index = parent;
            }
        }

        void maxHeapifyDown(int index) {
        int n = maxHeap.size();

        while (true) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < n &&
                maxHeap[left].priority > maxHeap[largest].priority)
                largest = left;

            if (right < n &&
                maxHeap[right].priority > maxHeap[largest].priority)
                largest = right;

            if (largest == index)
                break;

            swapMax(index, largest);
            index = largest;
        }
    }

    void removeFromMinHeap(int index) {
        int last = minHeap.size() - 1;

        if (index != last) {
            swapMin(index, last);
        }

        minIndex.erase(minHeap[last].id);
        minHeap.pop_back();

        if (index < minHeap.size()) {
            minHeapifyDown(index);
            minHeapifyUp(index);
        }
    }

    void removeFromMaxHeap(int index) {
        int last = maxHeap.size() - 1;

        if (index != last) {
            swapMax(index, last);
        }

        maxIndex.erase(maxHeap[last].id);
        maxHeap.pop_back();

        if (index < maxHeap.size()) {
            maxHeapifyDown(index);
            maxHeapifyUp(index);
        }
    }
        
    void saveToFile() {
        ofstream file(FILE_NAME);

        for (const auto &e : minHeap)
            file << e.id << "|" << e.priority << "|" << e.value << "\n";
    }

    void loadFromFile() {
        ifstream file(FILE_NAME);

        if (!file.is_open())
            return;

        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string idStr, priorityStr, value;

            getline(ss, idStr, '|');
            getline(ss, priorityStr, '|');
            getline(ss, value);

            if (!idStr.empty() && !priorityStr.empty())
                insert(stoi(idStr), stoi(priorityStr), value, false);
        }
    }

    void insert(int id, int priority, string value, bool save) {
        Element e{id, priority, value};

        minHeap.push_back(e);
        minIndex[id] = minHeap.size() - 1;
        minHeapifyUp(minHeap.size() - 1);

        maxHeap.push_back(e);
        maxIndex[id] = maxHeap.size() - 1;
        maxHeapifyUp(maxHeap.size() - 1);

        if (save)
            saveToFile();
    }

    public:
        PersistentPriorityQueue() {
            loadFromFile();
        }

        void insert(int id, int priority, string value){
            if (minIndex.count(id))
                throw runtime_error("ID already exists");

            insert(id, priority, value, true);
        }

        Element extract_min(){
            if (minHeap.empty()) {
                throw runtime_error("Priority queue is empty");
            }

            Element result = minHeap[0];

            int maxPos = maxIndex[result.id];

            removeFromMinHeap(0);
            removeFromMaxHeap(maxPos);

            saveToFile();
            return result;
        }

        Element extract_max() {
          if (maxHeap.empty()) {
            throw runtime_error("Priority queue is empty");
          }

          Element result = maxHeap[0];

          int minPos = minIndex[result.id];

          removeFromMaxHeap(0);
          removeFromMinHeap(minPos);

          saveToFile();
          return result;
        }

        Element peek(){
            if (minHeap.empty()) {
              throw runtime_error("Priority queue is empty");
            }
            return minHeap[0];
        }

        bool update(int id, int newPriority, string newValue){
            if (!minIndex.count(id)) {
                return false;
            }

            delete_element(id);
            insert(id, newPriority, newValue);

            return true;
        }

        bool delete_element(int id){
            if (!minIndex.count(id)) {
                return false;
            }

            int minPos = minIndex[id];
            int maxPos = maxIndex[id];

            removeFromMinHeap(minPos);
            removeFromMaxHeap(maxPos);

            saveToFile();
            return true;
        }

        bool is_empty(){
            return minHeap.empty();
        }
};



int main() {
    PersistentPriorityQueue pq;

    pq.insert(1, 10, "Task A");
    pq.insert(2, 5, "Task B");
    pq.insert(3, 20, "Task C");

    cout << "Peek: " << pq.peek().value << endl;

    cout << "Extract Min: "
         << pq.extract_min().value << endl;

    cout << "Extract Max: "
         << pq.extract_max().value << endl;

    pq.insert(4, 15, "Task D");

    pq.update(4, 2, "Updated Task D");

    pq.delete_element(4);

    cout << "Is Empty: "
         << (pq.is_empty() ? "Yes" : "No") << endl;

    return 0;
}