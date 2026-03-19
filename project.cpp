#include <iostream>
#include <cstring>
#include <vector>
#include <sstream>
#include <fstream>
using namespace std;

class Record // done
{
private:
    int id;
    string name;
    string password;
    string email;

public:
    Record() // default constructor
    {
        id = 0;
        name = "";
        email = "";
        password = "";
    }

    Record(int a, string b, string c, string d) // parametrized constructor
    {
        id = a;
        name = b;
        email = c;
        password = d;
    }

    Record(const Record &r) // copy constructor
    {
        id = r.id;
        name = r.name;
        email = r.email;
        password = r.password;
    }

    //------------- Operation OR Methods ----------------
    void display()
    {
        cout << "NAME     : " << name << endl;
        cout << "EMAIL    : " << email << endl;
        cout << "PASSWORD : " << password << endl;
        cout << "ID       : " << id << endl;
    }

    //------------- SETTER FUNCTION --------------
    void set_id(int a)
    {
        id = a;
    }
    void set_name(string b)
    {
        name = b;
    }
    void set_password(string c)
    {
        password = c;
    }
    void set_email(string d)
    {
        email = d;
    }

    //--------------- GETTER FUNCTION ----------------

    string get_name()
    {
        return name;
    }
    string get_email()
    {
        return email;
    }
    string get_password()
    {
        return password;
    }
    int get_id()
    {
        return id;
    }

    ~Record() = default;
};
class Table // done
{
private:
    string tablename;
    vector<Record> record;

public:
    Table() // default constructor
    {
        tablename = "";
    }
    Table(string name) // parametrized constructor
    {
        tablename = name;
    }
    void insertRecord(const Record &r)
    {
        record.push_back(r); // record has been inserted
        // savetable();
    }
    void deleteRecord(int a)
    {
        for (int i = 0; i < record.size(); i++)
        {
            if (a == record[i].get_id())
            {
                record.erase(record.begin() + i);
                cout << "Record Deleted Successfully" << endl;
                return;
            }
        }
        // savetable();
        cout << "Record Not Found" << endl;
    }
    void menu()
    {
        cout << "1- Name" << endl;
        cout << "2- Password" << endl;
        cout << "3- Email" << endl;
        cout << "Please Select The Above Option : ";
    }
    void updateRecord()
    {
        int id;
        int choice;
        cout << "Enter The ID : ";
        cin >> id;
        cin.ignore();
        for (int i = 0; i < record.size(); i++)
        {
            if (id == record[i].get_id())
            {
                menu();
                cin >> choice;
                if (choice == 1)
                {
                    string n;
                    cout << "Enter the Updated Name : ";
                    cin.ignore();
                    getline(cin, n);

                    // going to set the new value of the name
                    record[i].set_name(n);
                    cout << "Record Updated" << endl;
                    return;
                }

                else if (choice == 2)
                {
                    string p;
                    cout << "Enter the Updated Password : ";
                    cin.ignore();
                    getline(cin, p);

                    // going to set the new value of the password
                    record[i].set_password(p);
                    cout << "Record Updated" << endl;
                    return;
                }

                else if (choice == 3)
                {
                    string e;
                    cout << "Enter the Updated Email : ";
                    cin.ignore();
                    getline(cin, e);

                    // going to set the new value of the email.
                    record[i].set_email(e);
                    cout << "Record Updated" << endl;
                    return;
                }
            }
        }
        cout << "Record Not Found" << endl;
    }
    void Display()
    {
        if (record.empty())
        {
            cout << "Record Not Found" << endl;
            return;
        }
        for (int i = 0; i < record.size(); i++)
        {
            record[i].display();
        }
    }
    // -------------- GETTER FUNCTION ----------------
    vector<Record> &getallrecord()
    {
        return record;
    }
    string get_name()
    {
        return tablename;
    }
};

class FileManager
{
private:
public:
    void savetable(Table &t)
    {
        vector<Record> &rec = t.getallrecord();
        string filename = t.get_name() + ".txt";
        ofstream file(filename);
        if (file.is_open())
        {
            for (int i = 0; i < rec.size(); i++)
            {
                file << rec[i].get_id() << "," << rec[i].get_name() << "," << rec[i].get_email() << "," << rec[i].get_password() << endl;
            }
        }

        file.close();
    }
    void loadtable(Table &t)
    {
        string filename = t.get_name() + ".txt";
        ifstream file(filename);
        if (!file.is_open())
        {
            return;
        }
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            string id, email, name, password;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, email, ',');
            getline(ss, password, ',');

            Record r(stoi(id), name, email, password);
            t.insertRecord(r);
        }
        file.close();
    }
    // void deletetablefile();
};

class Database // done
{
private:
    vector<pair<string, Table>> table;

public:
    void create_table(string name)
    {
        for (int i = 0; i < table.size(); i++)
        {
            if (table[i].first == name)
            {
                cout << "Table Exist" << endl;
                return;
            }
        }

        table.push_back({name, Table(name)});
        cout << "Table "<<name<<" has been created" << endl;
    }
    void delete_table(string name)
    {
        for (int i = 0; i < table.size(); i++)
        {
            if (table[i].first == name)
            {
                table.erase(table.begin() + i);
                cout << "Table Deleted Successfully" << endl;
                return;
            }
        }
        cout << "Table Not Found" << endl;
    }
    void show_table()
    {
        if (table.empty())
        {
            cout << "No Tables Found" << endl;
        }
        for (int i = 0; i < table.size(); i++)
        {
            cout << "- " << table[i].first << endl;
        }
    }

    Table *gettable(string name)
    {
        for (int i = 0; i < table.size(); i++)
        {
            if (table[i].first == name)
            {
                return &table[i].second;
            }
        }
        return nullptr;
    }
};
class QueryParser // done
{
private:
    string command;
    vector<string> token;

public:
    void parse(string command)
    {
        token.clear(); // clear the old data

        stringstream s(command);
        string word;
        while (s >> word)
        {
            token.push_back(word); // stores each words
        }
    }
    string get_commandtype() // get command types mean that "insert , delete , update, select"
    {
        if (token.empty())
        {
            return "";
        }
        else
        {
            return token[0];
        }
    }
    string get_tablename() // to get to know the name of the table
    {
        if (!token.empty() && token.size() > 1)
        {
            return token[1];
        }
        return "";
    }
    int getid_table()
    {
        if (!token.empty())
        {
            if (token.size() > 2)
            {
                return stoi(token[2]);
            }
        }

        return 0;
    }
    vector<string> get_argument() // get the argument
    {
        vector<string> arg;
        for (int i = 2; i < token.size(); i++)
        {
            arg.push_back(token[i]);
        }
        return arg;
    }
};

class DatabaseEngine
{
private:
    Database db;     // create the instance of the database class..
    QueryParser par; // create the instance of the query parser class..
    FileManager file;

public:
    DatabaseEngine()
    {
    }
    void executecommand(string a)
    {
        // string command;
        // cout << "Enter The Command : ";
        // getline(cin, command);

        par.parse(a);

        string type = par.get_commandtype();
        if (type == "CREATE")
        {
            handlecreate();
            return;
        }
        else if (type == "DROP")
        {
            handledrop();
            return;
        }
        else if (type == "SHOW")
        {
            handleshow();
            return;
        }
        else if (type == "INSERT")
        {
            handleinsert();
            return;
        }
        else if (type == "UPDATE")
        {
            handleupdate();
            return;
        }
        else if (type == "SELECT")
        {
            handleselect();
            return;
        }
        else if (type == "DELETE")
        {
            handledelete();
            return;
        }
        else
        {
            cout << "Invalid Command" << endl;
        }
    }
    void handlecreate()
    {
        string name;
        // cout << "Enter The Table Name : " << endl;
        // getline(cin, name);
        name = par.get_tablename();
        db.create_table(name);
        Table *t = db.gettable(name);
        if (t != nullptr)
        {
            file.loadtable(*t);
        }
    }
    void handledrop()
    {
        string name;
        // cout << "Enter The Table Name : " << endl;
        // getline(cin, name);
        name = par.get_tablename();
        db.delete_table(name);
    }
    void handleshow()
    {
        db.show_table();
    }
    void handleinsert() // insert student 101 ALI 20
    {
        string name = par.get_tablename();
        Table *t = db.gettable(name);
        if (t == nullptr)
        {
            cout << "Table Not Found" << endl;
            return;
        }
        vector<string> arg = par.get_argument();
        if (arg.size() < 4)
        {
            cout << "Invalid Argument For INSERT" << endl;
            return;
        }
        int id = stoi(arg[0]);
        string n = arg[1];
        string email = arg[2];
        string password = arg[3];

        Record r(id, n, email, password);
        t->insertRecord(r);
        file.savetable(*t);
        cout << "DATA HAS INSERTED" << endl;
    }
    void handleselect() // select student
    {
        string name = par.get_tablename();
        Table *t = db.gettable(name);
        if (t == nullptr)
        {
            cout << "Table Not Found" << endl;
            return;
        }
        else
        {
            t->Display();
        }
    }
    void handledelete() // DELETE student 101
    {
        string name = par.get_tablename();
        Table *t = db.gettable(name);
        if (t == nullptr)
        {
            cout << "Table Not Found" << endl;
            return;
        }

        vector<string> arg = par.get_argument();
        if (arg.size() < 1)
        {
            cout << "Invalid Argument for DELETE" << endl;
            return;
        }
        int id = stoi(arg[0]);
        t->deleteRecord(id);
        file.savetable(*t);
    }
    void handleupdate()
    {
        string name = par.get_tablename();
        Table *t = db.gettable(name);
        if (t == nullptr)
        {
            cout << "Table Not Found" << endl;
            return;
        }
        t->updateRecord();
        file.savetable(*t);
    }
};

int main()
{
    DatabaseEngine engine;
    string command;

    while (true)
    {
        cout << "-------------- MINI SQL DATABASE ENGINE ------------------" << endl;
        cout << "1- CREATE TABLE  " << endl;
        cout << "2- INSERT TABLE ID, NAME, EMAIL, PASSWORD" << endl;
        cout << "3- SELECT TABLE  " << endl;
        cout << "4- DELETE TABLE ID " << endl;
        cout << "5- UPDATE TABLE " << endl;
        cout << "6- DROP TABLE " << endl;
        cout << "7- SHOW" << endl;
        cout << "8- EXIT" << endl;

        cout << "ENTER THE COMMAND : ";
        getline(cin, command);

        if (command == "EXIT")
        {
            break;
        }
        engine.executecommand(command);
    }
    return 0;
}