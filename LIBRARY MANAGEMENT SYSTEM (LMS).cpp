#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <fstream>
#include <limits>

using namespace std;

void clearScreen() {
    system("cls");
}

void pauseScreen() {
    cout << "\n\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

#ifdef _WIN32
    #define stricmp _stricmp
#else
    #include <strings.h>
    #define stricmp strcasecmp
#endif

class book {
    char bno[6];
    char bname[50];
    char aname[20];
public:
    void createbook() {
        cout << "\nNEW BOOK ENTRY...\n";
        cout << "\nEnter Book No.: ";
        cin >> bno;
        cin.ignore();
        cout << "\nEnter Book Name: ";
        cin.getline(bname, 50);
        cout << "\nEnter Author Name: ";
        cin.getline(aname, 20);
        cout << "\n\nBook Created..";
    }

    void showbook() {
        cout << "\nBook Number  : " << bno;
        cout << "\nBook Name    : " << bname;
        cout << "\nAuthor Name  : " << aname;
    }

    void modifybook() {
        cout << "\nBook Number: " << bno;
        cin.ignore();
        cout << "\nModify Book Name: ";
        cin.getline(bname, 50);
        cout << "\nModify Author's Name: ";
        cin.getline(aname, 20);
    }

    char* retbno() {
        return bno;
    }

    void report() {
        cout << bno << setw(30) << bname << setw(30) << aname << endl;
    }
};

class student {
    char admno[6];
    char name[20];
    char stbno[6];
    int token;
public:
    void createstudent() {
        clearScreen();
        cout << "\nNEW STUDENT ENTRY...\n";
        cout << "\nEnter Admission No.: ";
        cin >> admno;
        cin.ignore();
        cout << "Enter Student Name: ";
        cin.getline(name, 20);
        token = 0;
        stbno[0] = '\0';
        cout << "\n\nStudent Record Created...";
    }

    void showstudent() {
        cout << "\nAdmission Number : " << admno;
        cout << "\nStudent Name     : " << name;
        cout << "\nNo of Book Issued: " << token;
        if (token == 1) {
            cout << "\nBook Number: " << stbno;
        }
    }

    void modifystudent() {
        cout << "\nAdmission No. " << admno;
        cin.ignore();
        cout << "\nModify Student Name: ";
        cin.getline(name, 20);
    }

    char* retadmno() { return admno; }
    char* retstbno() { return stbno; }
    int rettoken()   { return token; }
    void addtoken()  { token = 1; }
    void resettoken(){ token = 0; }

    void getstbno(char t[]) {
        strcpy(stbno, t);
    }

    void report() {
        cout << "\t" << admno << setw(20) << name << setw(10) << token << endl;
    }
};

fstream fp, fp1;
book bk;
student st;

void writebook() {
    char ch;
    fp.open("book.dat", ios::out | ios::app);
    do {
        clearScreen();
        bk.createbook();
        fp.write((char*)&bk, sizeof(book));
        cout << "\n\nDo you want to add more record? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    fp.close();
}

void writestudent() {
    char ch;
    fp.open("student.dat", ios::out | ios::app);
    do {
        clearScreen();
        st.createstudent();
        fp.write((char*)&st, sizeof(student));
        cout << "\n\nDo you want to add more record? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    fp.close();
}

void displayspb(char n[]) {
    cout << "\nBOOK DETAILS\n";
    int flag = 0;
    fp.open("book.dat", ios::in);
    while (fp.read((char*)&bk, sizeof(book))) {
        if (stricmp(bk.retbno(), n) == 0) {
            bk.showbook();
            flag = 1;
        }
    }
    fp.close();
    if (flag == 0)
        cout << "\n\nBook does not exist";
    pauseScreen();
}

void displaysps(char n[]) {
    cout << "\nSTUDENT DETAILS\n";
    int flag = 0;
    fp.open("student.dat", ios::in);
    while (fp.read((char*)&st, sizeof(student))) {
        if (stricmp(st.retadmno(), n) == 0) {
            st.showstudent();
            flag = 1;
        }
    }
    fp.close();
    if (flag == 0)
        cout << "\n\nStudent does not exist";
    pauseScreen();
}

void modifybook() {
    char n[6];
    int found = 0;
    clearScreen();
    cout << "\n\nMODIFY BOOK RECORD...";
    cout << "\n\nEnter the Book No.: ";
    cin >> n;
    fp.open("book.dat", ios::in | ios::out);
    while (fp.read((char*)&bk, sizeof(book)) && found == 0) {
        if (stricmp(bk.retbno(), n) == 0) {
            bk.showbook();
            cout << "\nEnter the new details of book:";
            bk.modifybook();
            int pos = -1 * sizeof(bk);
            fp.seekp(pos, ios::cur);
            fp.write((char*)&bk, sizeof(book));
            cout << "\n\nRecord Updated";
            found = 1;
        }
    }
    fp.close();
    if (found == 0)
        cout << "\n\nRecord Not Found";
    pauseScreen();
}

void modifystudent() {
    char n[6];
    int found = 0;
    clearScreen();
    cout << "\n\nMODIFY STUDENT RECORD...";
    cout << "\n\nEnter the Admission No.: ";
    cin >> n;
    fp.open("student.dat", ios::in | ios::out);
    while (fp.read((char*)&st, sizeof(student)) && found == 0) {
        if (stricmp(st.retadmno(), n) == 0) {
            st.showstudent();
            cout << "\nEnter the new details of student:";
            st.modifystudent();
            int pos = -1 * sizeof(st);
            fp.seekp(pos, ios::cur);
            fp.write((char*)&st, sizeof(student));
            cout << "\n\nRecord Updated";
            found = 1;
        }
    }
    fp.close();
    if (found == 0)
        cout << "\n\nRecord Not Found";
    pauseScreen();
}

void deletestudent() {
    char n[6];
    int flag = 0;
    clearScreen();
    cout << "\n\n\n\tDELETE STUDENT...";
    cout << "\n\nEnter the Admission No.: ";
    cin >> n;
    fp.open("student.dat", ios::in | ios::out);
    fstream fp2;
    fp2.open("temp.dat", ios::out);
    fp.seekg(0, ios::beg);
    while (fp.read((char*)&st, sizeof(student))) {
        if (stricmp(st.retadmno(), n) != 0)
            fp2.write((char*)&st, sizeof(student));
        else
            flag = 1;
    }
    fp2.close();
    fp.close();
    remove("student.dat");
    rename("temp.dat", "student.dat");
    if (flag == 1)
        cout << "\n\n\tRecord Deleted..";
    else
        cout << "\n\nRecord Not Found";
    pauseScreen();
}

void deletebook() {
    char n[6];
    int flag = 0;
    clearScreen();
    cout << "\n\n\n\tDELETE BOOK...";
    cout << "\n\nEnter the Book No.: ";
    cin >> n;
    fp.open("book.dat", ios::in | ios::out);
    fstream fp2;
    fp2.open("Temp.dat", ios::out);
    fp.seekg(0, ios::beg);
    while (fp.read((char*)&bk, sizeof(book))) {
        if (stricmp(bk.retbno(), n) != 0)
            fp2.write((char*)&bk, sizeof(book));
        else
            flag = 1;
    }
    fp2.close();
    fp.close();
    remove("book.dat");
    rename("Temp.dat", "book.dat");
    if (flag == 1)
        cout << "\n\n\tRecord Deleted...";
    else
        cout << "\n\nRecord Not Found";
    pauseScreen();
}

void displayalls() {
    clearScreen();
    fp.open("student.dat", ios::in);
    if (!fp) {
        cout << "File Could Not Be Opened";
        pauseScreen();
        return;
    }
    cout << "\n\n\t\tStudent List\n\n";
    cout << "==================================================================\n";
    cout << "\tAdmission No." << setw(10) << "Name" << setw(20) << "Book Issued\n";
    cout << "==================================================================\n";
    while (fp.read((char*)&st, sizeof(student)))
        st.report();
    fp.close();
    pauseScreen();
}

void displayallb() {
    clearScreen();
    fp.open("book.dat", ios::in);
    if (!fp) {
        cout << "File Could Not Be Opened";
        pauseScreen();
        return;
    }
    cout << "\n\n\t\tBook List\n\n";
    cout << "==================================================================\n";
    cout << "\tBook No." << setw(20) << "Book Name" << setw(25) << "Book Author\n";
    cout << "==================================================================\n";
    while (fp.read((char*)&bk, sizeof(book)))
        bk.report();
    fp.close();
    pauseScreen();
}

void bookissue() {
    char sn[6], bn[6];
    int found = 0, flag = 0;
    clearScreen();
    cout << "\n\nBOOK ISSUE...";
    cout << "\n\n\tEnter Admission No.: ";
    cin >> sn;
    fp.open("student.dat", ios::in | ios::out);
    fp1.open("book.dat", ios::in | ios::out);
    while (fp.read((char*)&st, sizeof(student)) && found == 0) {
        if (stricmp(st.retadmno(), sn) == 0) {
            found = 1;
            if (st.rettoken() == 0) {
                cout << "\n\n\tEnter The Book No.: ";
                cin >> bn;
                while (fp1.read((char*)&bk, sizeof(book)) && flag == 0) {
                    if (stricmp(bk.retbno(), bn) == 0) {
                        flag = 1;
                        st.addtoken();
                        st.getstbno(bk.retbno());
                        int pos = -1 * sizeof(st);
                        fp.seekp(pos, ios::cur);
                        fp.write((char*)&st, sizeof(student));
                        cout << "\n\n\tBook Issued Successfully";
                        cout << "\n\n\tPlease note the issue date and return within 15 days.";
                        cout << "\n\tFine: Rs.15 per day after due date.";
                    }
                }
                if (flag == 0)
                    cout << "\n\nBook No. Does Not Exist";
            } else {
                cout << "\n\nYou Have Not Returned The Last Book";
            }
        }
    }
    if (found == 0)
        cout << "\n\nStudent Record Not Found...";
    pauseScreen();
    fp.close();
    fp1.close();
}

void bookdeposit() {
    char sn[6];
    int found = 0, flag = 0, day, fine;
    clearScreen();
    cout << "\n\nBOOK DEPOSIT...";
    cout << "\n\n\tEnter Admission No. Of Student: ";
    cin >> sn;
    fp.open("student.dat", ios::in | ios::out);
    fp1.open("book.dat", ios::in | ios::out);
    while (fp.read((char*)&st, sizeof(student)) && found == 0) {
        if (stricmp(st.retadmno(), sn) == 0) {
            found = 1;
            if (st.rettoken() == 1) {
                while (fp1.read((char*)&bk, sizeof(book)) && flag == 0) {
                    if (stricmp(bk.retbno(), st.retstbno()) == 0) {
                        flag = 1;
                        bk.showbook();
                        cout << "\n\nIn How Many Days Book Deposited: ";
                        cin >> day;
                        if (day > 15) {
                            fine = (day - 15) * 15;
                            cout << "\n\nFine = Rs." << fine;
                        }
                        st.resettoken();
                        int pos = -1 * sizeof(st);
                        fp.seekp(pos, ios::cur);
                        fp.write((char*)&st, sizeof(student));
                        cout << "\n\n\tBook Deposited Successfully";
                    }
                }
                if (flag == 0)
                    cout << "\n\nBook No. Does Not Exist";
            } else {
                cout << "\n\nNo Book Issued To This Student";
            }
        }
    }
    if (found == 0)
        cout << "\n\nStudent Record Not Found...";
    pauseScreen();
    fp.close();
    fp1.close();
}

void start() {
    clearScreen();
    cout << "\n\n\n\n";
    cout << "\t\t===================================\n";
    cout << "\t\t       LIBRARY MANAGEMENT          \n";
    cout << "\t\t             SYSTEM                \n";
    cout << "\t\t===================================\n";
    cout << "\t\t         by: Talha                 \n";
    pauseScreen();
}

void adminmenu() {
    clearScreen();
    int ch2;
    cout << "\n\n\n\tADMINISTRATOR MENU";
    cout << "\n\n\t1.  CREATE STUDENT RECORD";
    cout << "\n\n\t2.  DISPLAY ALL STUDENT RECORDS";
    cout << "\n\n\t3.  DISPLAY SPECIFIC STUDENT RECORD";
    cout << "\n\n\t4.  MODIFY STUDENT RECORD";
    cout << "\n\n\t5.  DELETE STUDENT RECORD";
    cout << "\n\n\t6.  CREATE BOOK";
    cout << "\n\n\t7.  DISPLAY ALL BOOKS";
    cout << "\n\n\t8.  DISPLAY SPECIFIC BOOK";
    cout << "\n\n\t9.  MODIFY BOOK RECORD";
    cout << "\n\n\t10. DELETE BOOK RECORD";
    cout << "\n\n\t11. BACK TO MAIN MENU";
    cout << "\n\n\tPLEASE ENTER YOUR CHOICE (1-11): ";
    cin >> ch2;
    switch (ch2) {
        case 1: writestudent(); break;
        case 2: displayalls(); break;
        case 3: {
            char num[6];
            clearScreen();
            cout << "\n\n\tPlease enter Admission No.: ";
            cin >> num;
            displaysps(num);
            break;
        }
        case 4: modifystudent(); break;
        case 5: deletestudent(); break;
        case 6: writebook(); break;
        case 7: displayallb(); break;
        case 8: {
            char num[6];
            clearScreen();
            cout << "\n\n\tPlease enter Book No.: ";
            cin >> num;
            displayspb(num);
            break;
        }
        case 9: modifybook(); break;
        case 10: deletebook(); break;
        case 11: return;
        default: cout << "\n\nInvalid choice";
    }
    adminmenu();
}

int main() {
    char ch;
    clearScreen();
    start();
    do {
        clearScreen();
        cout << "\n\n\n\t MAIN MENU";
        cout << "\n\n\t1. BOOK ISSUE";
        cout << "\n\n\t2. BOOK DEPOSIT";
        cout << "\n\n\t3. ADMINISTRATOR MENU";
        cout << "\n\n\t4. EXIT";
        cout << "\n\n\t PLEASE SELECT YOUR OPTION (1-4): ";
        cin >> ch;
        switch (ch) {
            case '1': bookissue(); break;
            case '2': bookdeposit(); break;
            case '3': adminmenu(); break;
            case '4': exit(0); break;
            default: cout << "\n\nINVALID CHOICE";
        }
    } while (ch != '4');

    return 0;
}
