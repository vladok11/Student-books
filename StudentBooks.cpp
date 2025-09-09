#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <cctype>
#include <windows.h>
#include <sstream>
#include <cstdio>

using namespace std;

struct student{
    string firstName;
    string lastName;
    vector<int> numbers;
    float AvrgScore1;
};

class book{
    private:
    vector<student> students;
    public:
    int findStudent(string fName, string lName){
        for (size_t i = 0; i < students.size(); i++){
            if(students[i].firstName == fName && students[i].lastName == lName){
                return i;
            }
        }
        return -1;
    }
    void addStudent(){
        string fName, lName;
        cout << "Enter student name: ";
        cin >> fName;
        cout << "Enter student last name: ";
        cin >> lName;
        int a = findStudent(fName, lName);
        if (a == -1){
            students.push_back({fName, lName, {}});
            cout << "Student " << fName << ' ' << lName << " is added to this list" << endl;
            system("pause");
        } else {
            cout << "Student " << fName << ' ' << lName << " is already in this student book" << endl;
            system("pause");
        }
    }
    void addGrade(){
        string fName, lName;
        sortLNameUp();
        cout << "Enter student name: ";
        getline(cin, fName);
        cout << "Enter student last name: ";
        getline(cin, lName);
        int a = findStudent(fName, lName);
        if (a == -1){
            cout << "Student " << fName << ' ' << lName << " is not on the list, if you want you can add him and enter his grade." << endl;
            system("pause");
        } else {
            int grade;
            string str;
            bool tryagain = false;
            cout << "What grade should be given to student " << fName << ' ' << lName << ':' << endl;
            do{
                if (tryagain){
                    cout << "Try again: "; 
                }
                getline(cin, str);
                tryagain = true;
            } while (!all_of(str.begin(), str.end(), ::isdigit) && !str.empty());
            grade = stoi(str);
            students[a].numbers.push_back(grade);
            cout << "Grade " << grade << " added to student " << fName << ' ' << lName << " diary" << endl;
            system("pause");
        }
    }
    void AvrgScore(){
        for (size_t i = 0; i < students.size(); i++){
            float num = 0;
            for (size_t j = 0; j < students[i].numbers.size(); j++){
                num += students[i].numbers[j];
            }
            students[i].AvrgScore1 = num/students[i].numbers.size();
        }
        
    }
    void sortLNameUp(){
        sort(students.begin(), students.end(), [](const student& a, const student& b) {
            return a.lastName < b.lastName;
        });
        for (size_t i = 0; i < students.size(); i++){
            cout << "Student: " << students[i].firstName << ' ' << students[i].lastName << "    Avrg score:  " << students[i].AvrgScore1 << endl;
        }
    }
    void sortAvrgScoreUp(){
        sort(students.begin(), students.end(), [](const student& a, const student& b) {
            return a.AvrgScore1 > b.AvrgScore1;
        });    
        for (size_t i = 0; i < students.size(); i++){
            cout << "Student: " << students[i].firstName << ' ' << students[i].lastName << "    Avrg score:  " << students[i].AvrgScore1 << endl;
        }
        
    }
    void sortAvrgScoreDown(){
        sort(students.begin(), students.end(), [](const student& a, const student& b) {
            return a.AvrgScore1 < b.AvrgScore1;
        });    
        for (size_t i = 0; i < students.size(); i++){
            cout << "Student: " << students[i].firstName << ' ' << students[i].lastName << "    Avrg score:  " << students[i].AvrgScore1 << endl;
        }
    }
    void sortLNameDown(){
        sort(students.begin(), students.end(), [](const student& a, const student& b) {
            return a.lastName > b.lastName; 
        });
        for (size_t i = 0; i < students.size(); i++){
            cout << "Student: " << students[i].firstName << ' ' << students[i].lastName << "    Avrg score:  " << students[i].AvrgScore1 << endl;
        }
    }
    void readStudents(){
        AvrgScore();
        cout << "1.Exite" << endl << "Sort:" << endl << "     2.Avrg score up"<< endl << "     3.Avrg score down" << endl << "     4.Sort L Name up" << endl << "     5.Sort L Name down" << endl;
        string n;
        sortAvrgScoreUp();
        while (true){
            cout << "Enter num: ";
            getline(cin, n);
            system("cls");
            if (n[0] == '1'){
                return;
            }   
            if (n[0] == '2'){
                cout << "1.Exite" << endl << "Sort:" << endl << "     2.Avrg score up"<< endl << "     3.Avrg score down" << endl << "     4.Sort L Name up" << endl << "     5.Sort L Name down" << endl;
                cout << endl << endl;
                sortAvrgScoreUp();
            } else if (n[0] == '3'){
                cout << "1.Exite" << endl << "Sort:" << endl << "     2.Avrg score up"<< endl << "     3.Avrg score down" << endl << "     4.Sort L Name up" << endl << "     5.Sort L Name down" << endl;
                cout << endl << endl;
                sortAvrgScoreDown();
            } else if (n[0] == '4'){
                cout << "1.Exite" << endl << "Sort:" << endl << "     2.Avrg score up"<< endl << "     3.Avrg score down" << endl << "     4.Sort L Name up" << endl << "     5.Sort L Name down" << endl;
                cout << endl << endl;
                sortLNameUp();
            } else if (n[0] == '5'){
                cout << "1.Exite" << endl << "Sort:" << endl << "     2.Avrg score up"<< endl << "     3.Avrg score down" << endl << "     4.Sort L Name up" << endl << "     5.Sort L Name down" << endl;
                cout << endl << endl;
                sortLNameDown();
            }
        }
    }
    void AvrgNum(){
        string fName, lName;
        cout << "Enter student name: ";
        getline(cin, fName);
        cout << "Enter student last name: ";
        getline(cin, lName);
        int a = findStudent(fName, lName);
        if (a == -1){
            cout << "Student " << fName << ' ' << lName << " is not on the list." << endl;
        } else {
            if (students[a].numbers.empty()) {
                cout << "Student " << fName << ' ' << lName << " has no grades(" << endl;
                return;
            } else {
                AvrgScore();
                cout << "Student " << fName << ' ' << lName <<" average grade is " << students[a].AvrgScore1 << '.' << endl;
                system("pause");
                system("cls");
            }
        }
        
    }
    void chengeGND(){
        if(0 == students.size()){
            cout << "Dosent studens!!!" << endl;            
            system("pause");
            return;
        }
        sortLNameDown();
        string fName, lName;
        cout << "Enter student name: ";
        getline(cin, fName);
        cout << "Enter student last name: ";
        getline(cin, lName);
        size_t st = findStudent(fName, lName);
        if (st == -1){
            students.push_back({fName, lName, {}});
            cout << "Student " << fName << ' ' << lName << " is not on the list." << endl;
            system("pause");
        } else {
            while (true){
                system("cls");
                cout << "1.Change name" << endl;
                cout << "2.Change last name" << endl;
                cout << "3.Delete student" << endl;
                cout << "4.Change grade" << endl;
                cout << "5.Delete grade" << endl;
                cout << "6.Exit" << endl;
                cout << "Enter num: ";
                string str;
                getline(cin, str);
                if ('6' == str[0]){
                    system("cls");
                    return;
                } else if ('1' == str[0]) {
                    cout << "What name do you want to change: ";
                    bool g = true;
                    getline(cin, str);
                    for (size_t i = 0; i < students.size(); i++){
                        if (str == students[i].firstName && students[st].lastName == students[i].lastName){
                            cout << str << " " << lName << " student is already" << endl;
                            system("pause");
                            system("cls");
                            g = false;
                            break;
                        }
                    }
                    if (g){
                        students[st].firstName = str;
                        fName = str;
                        cout << "Name chenget" << endl;
                        system("pause");
                        system("cls");
                    }
                } else if ('2' == str[0]) {
                    cout << "What last name do you want to change: ";
                    bool g = true;
                    getline(cin, str);
                    for (size_t i = 0; i < students.size(); i++){
                        if (str == students[i].lastName && students[st].firstName == students[i].firstName){
                            cout << fName << " " << str << " student is already" << endl;
                            system("pause");
                            system("cls");
                            g = false;
                            break;
                        }
                    }
                    if (g){
                        students[st].lastName = str;
                        lName = str;
                        cout << students[st].firstName << ' ' << str << " last name chenget" << endl;
                        system("pause");
                        system("cls");
                    }
                } else if ('3' == str[0]) {
                    cout << "Are you sure you want to delete student " << fName << ' ' << lName << endl;
                    cout << "Yes or No" << endl;
                    cout << "   ";
                    getline(cin, str);
                    if (str[0] == 'Y' || str[0] == 'y'){
                        students.erase(students.begin() + st);
                        cout << fName << ' ' << lName << " student remove" << endl;
                        break;
                    } else {
                        cout << "Canceled" << endl;
                    }
                    system("pause");
                    system("cls");
                } else if ('4' == str[0]) {
                    if (0 == students[st].numbers.size()){
                        cout << "Student has no grades!" << endl;
                        system("pause");
                        continue;
                    }
                    cout << "Which grade do you want to change for student " << fName << ' ' << lName << " grade?" << endl;
                    for (size_t i = 0; i < students[st].numbers.size(); i++){
                        cout << i << '.' << students[st].numbers[i] << "    ";
                    }
                    cout << endl;
                    int numgrade = -1;
                    bool inputError = false;
                    cout << "What do you want to change the rating to: ";
                    do{
                        if (inputError){
                            cout << "Invalid input. Please enter a correct number: ";
                        }
                        getline(cin, str);
                        if (!str.empty() && all_of(str.begin(), str.end(), ::isdigit)){
                            numgrade = stoi(str);   
                        }
                        inputError = true;
                    } while (numgrade < 0 || numgrade >= students[st].numbers.size());
                    inputError = false;
                    cout << "Enter new grade: ";
                    do{
                        if (inputError){
                            cout << "Invalid input. Please enter a num: ";
                        }
                        getline(cin, str);
                        inputError = true;
                    } while (!all_of(str.begin(), str.end(), ::isdigit));
                    students[st].numbers[numgrade] = stoi(str);
                    cout << "Grade changed successfully!" << endl;
                    system("pause");
                    system("cls");
                } else if ('5' == str[0]) {
                    if (0 == students[st].numbers.size()){
                        cout << "Student has no grades!" << endl;
                        system("pause");
                        continue;
                    }
                    cout << "How do you want to remove the student " << fName << ' ' << lName << " grade?" << endl;
                    for (size_t i = 0; i < students[st].numbers.size(); i++){
                        cout << i << '.' << students[st].numbers[i] << "    ";
                    }
                    cout << endl;
                    int numgrade;
                    bool inputError = false;
                    cout << "Enter number student grade: ";
                    do{
                        if(inputError){
                            cout << "Enter corect number: ";
                        }
                        getline(cin, str);
                        if(!str.empty() && all_of(str.begin(), str.end(), ::isdigit)){
                            numgrade = stoi(str);
                        }
                        inputError = true;
                    } while (students[st].numbers.size() <= numgrade || 0 > numgrade);
                    cout << "Are you sure you want to delete student " << fName << ' ' << lName << " grade " << students[st].numbers[numgrade] << endl;
                    cout << "Yes or No" << endl;
                    cout << "   ";
                    getline(cin, str);
                    if (str[0] == 'Y' || str[0] == 'y'){
                        students[st].numbers.erase(students[st].numbers.begin() + numgrade);
                        cout << "grade remove" << endl;
                    } else {
                        cout << "Canceled" << endl;
                    }
                    system("pause");
                    system("cls");
                }
            }
        }
    }
    void saveTF(string FileName){
        ofstream file(FileName);
        if(!file){
            cout << "Eror not open file";
            return;
        }
        for(const auto& student : students){
            file << student.lastName << " " << student.firstName << " " << student.AvrgScore1 << " "; 
            for (int grade : student.numbers) {
                file << grade << " ";
            }
            file << endl;
        }
        file.close();
    }
    void loadFile(string fileName){
        ifstream file(fileName);
        if(!file){
            return;
        }
        string line;
        while(getline(file, line)){
            istringstream iss(line);
            student S;
            iss >> S.firstName >> S.lastName >> S.AvrgScore1;
            int grade;
            while(iss >> grade){
                S.numbers.push_back(grade);
            }
            students.push_back(S);       
        }
        
        file.close(); 
    }
    vector<string> loadListNameFiles(){
        ifstream file("NamesFiles.txt");
        if(!file){
            return {};
        }
        vector<string> strV;
        string line;
        while(getline(file, line)){
            strV.push_back(line);
        }
        file.close();
        return strV; 
    }
    void saveListNameFiles(vector<string> NameFiles){
        ofstream file("NamesFiles.txt");
        if(!file){
            cout << "Eror";
            return;
        }
        for(const auto& i : NameFiles){
                file << i << endl;
        }
        file.close();
    }
    void firstmenu(){
        system("cls");
        vector<string> g;
        g = loadListNameFiles();
        while (true){
            cout << "1.New student book" << endl;
            cout << "2.Load student book" << endl;
            cout << "3.Delete student book" << endl;
            cout << "      4.Exite" << endl;
            cout << "Enter num: ";
            char num;
            cin >> num;
            string a;
            system("cls");
            if (num == '1'){
                cout << "Enter name: ";
                cin.ignore();
                getline(cin, a);
                while (true){
                    bool s = true;
                    for (size_t i = 0; i < g.size(); i++){
                        if (a == g[i]){
                            cout << "try again: ";
                            cin >> a;
                            s = false;
                            break;
                        }
                    }
                    if (s){
                        g.push_back(a);
                        saveListNameFiles(g);
                        menu(a);
                        saveListNameFiles(g);
                        break;
                    }
                }
            } else if (num == '2') {
                if (g.size() == 0){
                    cout << "Nothing, add new student book" << endl;
                    system("pause");
                    system("cls");
                } else {
                    while (true){
                        cout << "       Students books" << endl;
                        for (size_t i = 0; i < g.size(); i++){
                            cout << i << '.' << g[i] << endl;
                        }
                        cout << g.size() << ".Exit" << endl;
                        cout << endl << endl;
                        string str;
                        do{
                            cout << "Chose student book a num: ";
                            cin >> str;
                            cin.ignore();
                        } while (!all_of(str.begin(), str.end(), ::isdigit));
                        int num1 = stoi(str);
                        if (num1 < 0 || num1 > g.size()){
                            cout << "isnt student book try again" << endl;
                        } else {
                            if (g.size() == num1){
                                break;
                            }
                            menu(g[num1]);
                            break;
                            system("cls");
                        }
                    }
                }
            } else if (num == '3') {
                if (g.size() == 0){
                    cout << "Nothing, add new student book" << endl;
                    system("pause");
                    system("cls");
                } else {
                    cout << "       Students books" << endl;
                    for (size_t i = 0; i < g.size(); i++){
                        cout << i << '.' << g[i] << endl;
                    }
                    cout << g.size() << ".Exite" << endl << endl;
                    cout << "Chose student book: ";
                    string str;
                    int num1 = -1;
                    do{
                        cin >> str;
                        cout << "Try again: ";
                        if (all_of(str.begin(), str.end(), ::isdigit)){
                            num1 = stoi(str);
                        }
                    } while (num1 < 0 || num1 > g.size() + 1);
                    if (num1 != g.size()){
                        cout << "Are you sure you want to delete this student book?" << endl;
                        cout << "                      Yes or No" << endl;
                        char h;
                        cin >> h;
                        if (h == 'Y' || h == 'y'){
                            cout << g[num1] << " student book remove" << endl;
                            string fileName1 = g[num1];
                            const char* filename = fileName1.c_str();
                            remove(filename);
                            g.erase(g.begin() + num1);
                            saveListNameFiles(g);
                            system("pause");
                        }
                    }
                    system("cls");
                }
            } else if (num == '4') {
                system("cls");
                break;
            } else {
                cout << "   Try again" << endl;
            }
        }
        saveListNameFiles(g);
    }
    void studentGrades(){
        string fName, lName;
        sortLNameUp();
        cout << "Enter first name student: ";
        getline(cin, fName);
        cout << "Enter last name student: ";
        getline(cin, lName);
        int numberStudent = findStudent(fName, lName);
        if (-1 == numberStudent){
            cout << "Student " << fName << ' ' << lName << " is not on the list." << endl;
            system("pause");
        } else {
            system("cls");
            cout << "Grades student " << fName << ' ' << lName << ':' << endl;
            for (size_t i = 1; i-1 < students[numberStudent].numbers.size(); i++){
                cout << students[numberStudent].numbers[i-1] << " | ";
                if (i % 10 == 0 && i > 1){
                    cout << endl;
                }
            }
            cout << endl;
            system("pause");
        }
    }
    void menu(string NameFile){
        system("cls");
        loadFile(NameFile);
        while (true){
            cout << "1.Add student" << endl;
            cout << "2.Add grade student" << endl;
            cout << "3.Looked avenger score student" << endl;
            cout << "4.List student" << endl;
            cout << "5.Remove student/grade or chenge Name/Last Name/Grade" << endl;
            cout << "6.Student grades" << endl;
            cout << "7.Exit" << endl;
            cout << "Enter number: ";
            string num;
            bool a = true;
            do{
                getline(cin, num);
                switch (num[0]){
                    case '7': system("cls"); saveTF(NameFile); return;
                    case '1': system("cls"); addStudent(); saveTF(NameFile); a = false; break;
                    case '2': system("cls"); addGrade(); saveTF(NameFile); a = false; break;
                    case '3': system("cls"); AvrgNum(); a = false; break;
                    case '4': system("cls"); readStudents(); a = false; break;
                    case '5': system("cls"); chengeGND(); saveTF(NameFile); a = false; break;
                    case '6': system("cls"); studentGrades(); a = false; break;
                }                
                cout << "Try again: ";
            } while (a);
            system("cls");
        }
    }
};

int main(){
    book studentsBook;
    studentsBook.firstmenu();
}