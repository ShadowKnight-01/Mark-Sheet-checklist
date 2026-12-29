// *********************************************************
// Program: main.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC2L
// Tutorial Class: TT6L
// Trimester: 2630
// Member_1: 262UC251VG | Balaamanikandan A/L Seelan | BALAAMANIKANDAN.SEELAN1@student.mmu.edu.my | 010-765 6265
// Member_2: ID | NAME | EMAIL | PHONE
// Member_3: ID | NAME | EMAIL | PHONE
// Member_4: ID | NAME | EMAIL | PHONE
// *********************************************************
// Task Distribution
// Member_1: 1)Open and read the .ms input file.
//           2)Read commands line by line and send it to corect function
//           3)display executed command create .txt file
//           4)handle errors.
// Member_2:
// Member_3:
// Member_4:
// *********************************************************

#include <iostream>
#include <fstream>   // to input file and output file
#include <string>
#include <algorithm>
#include <cctype>
#include <vector>
using namespace std; // to use cout

vector<string>> studentRecords;
vector<string> collumnType;

bool isInteger(string value)
{
    if (value == "")
    {
        return false;
    }

    for (int i = 0; i < value.length(); i++)
    {
        if (!isdigit(value[i]))
        {
            return false;
        }
    }

    return true;
}

bool checkColumnCount(vector<string> student)
{
    if (student.size() == collumnType.size())
    {
        return true;
    }

    return false;
}

bool checkDataTypes(vector<string> student)
{
    for (int i = 0; i < student.size(); i++)
    {
        if (collumnType[i] == "int")
        {
            if (!isInteger(student[i]))
            {
                return false;
            }
        }
    }

    return true;
}

bool checkPosition(int position)
{
    if (position < 0)
    {
        return false;
    }

    if (position > studentRecords.size())
    {
        return false;
    }

    return true;
}

bool insertStudent(vector<string> student, int position)
{
    if (!checkColumnCount(student))
    {
        cout << "Wrong number of values." << endl;
        return false;
    }

    if (!checkDataTypes(student))
    {
        cout << "Wrong data type." << endl;
        return false;
    }

    if (!checkPosition(position))
    {
        cout << "Invalid position." << endl;
        return false;
    }

    studentRecords.insert(studentRecords.begin() + position, student);

    cout << "Student inserted." << endl;

    return true;
}

void printMarksheet()
{
    for (int i = 0; i < studentRecords.size(); i++)
    {
        for (int j = 0; j < studentRecords[i].size(); j++)
        {
            cout << studentRecords[i][j] << " ";
        }

        cout << endl;
    }
}

string trim(string text){
    size_t start = text.find_first_not_of(" \t");

    if(start==string::npos)
        return "";
    size_t end = text.find_last_not_of(" \t");
    return text.substr(start, end-start+1);
}

string clean(string text){ // Remove " mark and trailing comma
    text=trim(text);
    text.erase(remove(text.begin(), text.end(), '"'), text.end());

    if (!text.empty()&& text.back()==',')
        text.pop_back();
    return trim(text);
}

vector<string> extractValues(string text){
    vector<string> values;
    string value;
    bool insideQuote = false;

    for(int i=0;i<text.length();i++){
        char ch = text[i];

        if(ch=='"')
            insideQuote=!insideQuote;

        if (ch==',' && !insideQuote){
            values.push_back(clean(value));
            value="";
        }
        else{
            value+=ch;
        }
    }
    if(!trim(value).empty())
        values.push_back(clean(value));

    return values;
}

int main() {
    ifstream datain;
    ofstream dataout;
    string command, outfile, infile, marksheetName, insertMarksheet;
    int loc=0, comtyp=0;       //switch case does not support string

    vector<string> collumnName;
    vector<string> collumnType;
    vector<string> studentValues;


    datain.open("C:\\markbooks\\fileInput.ms");
    //string Nospace(string datain), Noq(string datain);
    if(!datain.is_open()){
        cout<<"Error: file not detected";
        return 1;
    }

    while(getline(datain, command)){ // read every input line per line

        if (command.empty()){continue;}   // skip empty line
        comtyp=0;  // reset command type

        // 1. CREATE FILE
        if (command.find("CREATE FILE") != string::npos){              // npos mean there are no command such as CREATE FILE
            cout<<">"<<command<<endl;
            outfile = clean(command.substr(command.find("CREATE FILE")+11));                      //make the file output name
            if(!outfile.empty() && outfile.back()==';'){
                outfile.pop_back();
            }
            dataout.open(outfile);
            if(!datain.is_open()){
                cout<<"Error: file cannot be created";
                return 1;
            }
            dataout<<">"<<command<<endl;
            comtyp=1;                                           // to use it later on switch case
        }

        // 2. MARKBOOK
        else if (command.find("MARKBOOKS") != string::npos){           // npos mean there are no command such as MARKBOOKS
            cout<<">"<<command<<endl;
            cout<<"C:\\markbooks\\fileInput.ms"<<endl;
            dataout<<">"<<command<<endl;
            dataout<<"C:\\markbooks\\fileInput.ms"<<endl;
            comtyp=2;
        }

        // 3. CREATE MARKSHEET
        else if (command.find("CREATE MARKSHEET") != string::npos){    // npos mean there are no command such as CREATE MARKSHEET
            cout<<">"<<command<<endl;
            dataout<<">"<<command<<endl;

            size_t start = command.find("CREATE MARKSHEET")+16;
            size_t end = command.find('(', start);

            marksheetName = trim(command.substr(start, end-start));

            collumnName.clear();
            collumnType.clear();

            while(command.find("});") == string::npos){  // extract collumn definition

                if (!getline(datain, command)){
                    cout<<"Error: Incomplete marksheet definition!";
                    break;
                }

                cout<<command<<endl;
                dataout<<command<<endl;

                if (command.find(':') != string::npos){  //Count collumn definition
                    size_t colon=command.find(':');
                    string name= command.substr(0, colon);
                    string type= command.substr(colon+1);

                    collumnName.push_back(clean(name));
                    collumnType.push_back(clean(type));
                }
            }//marksheetName, collumn.size()
            comtyp=3;
        }

        // 4. MARKSHEET
        else if (command.find("MARKSHEETS") != string::npos){          // npos mean there are no command such as MARKSHEETS
            cout<<">"<<command<<endl;
            dataout<<">"<<command<<endl;
            comtyp=4;
        }

        // 5. INSERT INTO
        else if (command.find("INSERT INTO ") != string::npos){        // npos mean there are no command such as INSERT INTO
            cout<<">"<<command<<endl;
            dataout<<">"<<command<<endl;

            size_t start = command.find("INSERT INTO")+11;
            size_t end = command.find(" LOC ", start);

            insertMarksheet = trim(command.substr(start, end-start));

            size_t locStart = end+5;
            size_t locEnd = command.find(" SET ", locStart);

            loc= stoi(trim(command.substr(locStart, locEnd-locStart)));

            size_t valueStart = command.find('[', locEnd);
            size_t valueEnd = command.find(']', valueStart);

            string data = command.substr(
                valueStart+1,
                valueEnd-valueStart-1
            );

            studentValues = extractValues(data);//insertMarksheet, loc

            if(insertMarksheet == marksheetName){
                insertStudent(studentValues, loc-1);
            }
            else{cout<<"Error: Marksheet does not exits!"<<endl;}

            comtyp=5;
        }

        // 6. PRINT
        else if (command.find("PRINT") != string::npos){               // npos mean there are no command such as PRINT
            cout<<">"<<command<<endl;
            dataout<<">"<<command<<endl;
            comtyp=6;
        }

        else{
            cout<<"Error: Invalid command:"<<command<<endl;
        }

        switch(comtyp){
            case 1:
                // CALL CREATE FILE function
                break;
            case 2:
                // CALL MARKBOOK function
                break;
            case 3:
                // CALL CREATE MARKSHEET function
                break;
            case 4:
                // CALL MARKSHEET function
                break;
            case 5:
                // CALL INSERT function
                break;
            case 6:
                // CALL PRINT function
                break;
        }
    }

    datain.close();
    dataout.close();

    return 0;
}

