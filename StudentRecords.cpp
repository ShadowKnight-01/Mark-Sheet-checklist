#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Stores all student records
vector<vector<string>> studentRecords;

// Insert one student into the marksheet
void insertStudent(const vector<string>& student)
{
    studentRecords.push_back(student);
    cout << "Student inserted successfully." << endl;
}
