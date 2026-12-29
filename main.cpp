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
// #include <iomanip>
#include <vector>
// #include <variant>
using namespace std;

using namespace std; // to use cout

//const int collumn=10;

/*void farhan
  void fahim
  void wazien*/

int main() {
    ifstream datain;
    ofstream dataout;
    string command, outfile, infile;
    int comtyp;       //switch case does not support string

    //vector<string> collumnName;
    //vector<string> collumnTyp;



    datain.open("C:\\markbooks\\fileInput.ms");

    if (command.find("CREATE FILE") != string::npos){              // npos mean there are no command such as CREATE FILE
        cout<<">"<<command<<endl;
        outfile = command.substr(11);                      //make the file output name
        comtyp=1;                                           // to use it later on switch case
    }
    else if (command.find("MARKBOOKS") != string::npos){           // npos mean there are no command such as MARKBOOKS
        cout<<">"<<command<<endl;
        cout<<"C:\\markbooks\\fileInput.ms";
        infile = command.substr(11);                       //make the file output name
        comtyp=2;
    }
    else if (command.find("CREATE MARKSHEET") != string::npos){    // npos mean there are no command such as CREATE MARKSHEET
        cout<<">"<<command<<endl;
        //while (getline(command, row) !="MARKSHEETS")
        comtyp=3;
    }
    else if (command.find("MARKSHEETS") != string::npos){          // npos mean there are no command such as MARKSHEETS
        cout<<">"<<command<<endl;
        comtyp=4;
    }
    else if (command.find("INSERT INTO ") != string::npos){        // npos mean there are no command such as INSERT INTO
        cout<<">"<<command<<endl;
        comtyp=5;
    }
    else if (command.find("PRINT") != npos){               // npos mean there are no command such as PRINT
        cout<<">"<<command<<endl;
        comtyp=6;
    }



    switch(comtyp){
        case 1:
            break;
        case 2:
            break;
        case 3:

            /*while (command.find("MARKSHEETS") != npos){

            }*/
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;

    }

    dataout.open(outfile);

    //switch
    //getline(datain, command);
    //fahim();

}

