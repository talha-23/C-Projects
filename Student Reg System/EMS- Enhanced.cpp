#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
using namespace std;
//===============CONSTANTS FOR NUMBERS=================
const int MAX_STUDENT_ID = 1000;
const short int MAX_COURSE_SEATS = 500;
const short int MAX_STUDENTS = 1000;
const short int MAX_COURSES = 100;
const short int MAX_PREREQS = 50;
const short int HASH_TABLE_SIZE = 100;
const short int TOP_COURSES_COUNT = 5;

//================= STUDENT CLASS =================
// yeh class student ki information store karegi
class student
{
public:
    short int id;
    string name;
    vector<string> completed; // courses jo student ne complete kiye hain
    vector<string> enrolled;  // courses jo student currently enroll hai

    student()
    {
        id = 0;
        name = "";
    }

    student(short int student_id, string student_name)
    {
        id = student_id;
        name = student_name;
    }

    void show_info()
    {
        cout << "\nSTUDENT INFORMATION:" << endl;
        cout << "====================" << endl;
        cout << "student id: " << id << endl;
        cout << "name: " << name << endl;

        cout << "completed courses: ";
        if (completed.empty())
        {
            cout << "none";
        }
        else
        {
            for (short int i = 0; i < completed.size(); i++)
            {
                cout << completed[i];
                if (i != completed.size() - 1)
                {
                    cout << ", ";
                }
            }
        }
        cout << endl;

        cout << "current enrollments: ";
        if (enrolled.empty())
        {
            cout << "none";
        }
        else
        {
            for (short int i = 0; i < enrolled.size(); i++)
            {
                cout << enrolled[i];
                if (i != enrolled.size() - 1)
                {
                    cout << ", ";
                }
            }
        }
        cout << endl;
        cout << "====================" << endl;
    }
};

//===============COURSE CLASS==============
// yeh class course ki information store karegi
class course
{
public:
    string code;
    string title;
    short int max_seats;
    short int enrolled_count;

    course()
    {
        max_seats = 0;
        enrolled_count = 0;
    }

    course(string course_code, string course_title, short int seats)
    {
        code = course_code;
        title = course_title;
        max_seats = seats;
        enrolled_count = 0;
    }

    void show_info()
    {
        cout << "\nCOURSE INFORMATION:" << endl;
        cout << "===================" << endl;
        cout << "course code: " << code << endl;
        cout << "title: " << title << endl;
        cout << "enrollment status: " << enrolled_count << "/" << max_seats << endl;
        cout << "available seats: " << (max_seats - enrolled_count) << endl;
        cout << "===================" << endl;
    }
};

//===============QUEUE IMPLEMENTATION=================
// yahan hum enrollment requests ko manage karenge FIFO order
class queue_node
{
public:
    short int student_id;
    string course_code;
    queue_node *next;

    queue_node(short int sid, string code)
    {
        student_id = sid;
        course_code = code;
        next = nullptr;
    }
};

class queue
{
private:
    queue_node *front;
    queue_node *rear;

public:
    queue()
    {
        front = nullptr;
        rear = nullptr;
    }

    bool is_empty()
    {
        return front == nullptr;
    }

    void push(short int student_id, string course_code)
    {
        queue_node *new_node = new queue_node(student_id, course_code);

        if (rear == nullptr)
        {
            front = rear = new_node;
            return;
        }

        rear->next = new_node;
        rear = new_node;
    }

    pair<short int, string> front_element() // function jo front node ka data return
    {
        if (front == nullptr)
        {
            return make_pair(0, "");
        }
        return make_pair(front->student_id, front->course_code);
    }

    void pop()
    {
        if (front == nullptr)
        {
            return;
        }

        queue_node *temp = front;
        front = front->next;

        if (front == nullptr)
        {
            rear = nullptr;
        }

        delete temp;
    }

    ~queue()
    {
        while (!is_empty())
        {
            pop();
        }
    }
};

//================STACK IMPLEMENTATION===========
// stack ko linked list ki help se implement kiya hai
// yahan hum action history ko manage karenge LIFO order mein
class stack_node
{
public:
    short int student_id;
    string course_code;
    stack_node *next;

    stack_node(short int sid, string code)
    {
        student_id = sid;
        course_code = code;
        next = nullptr;
    }
};

class stack
{
private:
    stack_node *top;

public:
    stack()
    {
        top = nullptr;
    }

    bool is_empty()
    {
        return top == nullptr;
    }

    void push(short int student_id, string course_code)
    {
        stack_node *new_node = new stack_node(student_id, course_code);
        new_node->next = top;
        top = new_node;
    }

    pair<short int, string> top_element()
    {
        if (top == nullptr)
        {
            return make_pair(0, "");
        }
        return make_pair(top->student_id, top->course_code);
    }

    void pop()
    {
        if (top == nullptr)
        {
            return;
        }

        stack_node *temp = top;
        top = top->next;
        delete temp;
    }

    ~stack()
    {
        while (!is_empty())
        {
            pop();
        }
    }
};

//=============== HASH MAP FOR STUDENT INDEX ==============
// yeh hash map student id ko unki position se map karega vector mein
// taaki O(1) average time mein student ko access kar sake
class hash_map_node_student
{
public:
    short int key;   // student id
    short int value; // index in all students vector
    hash_map_node_student *next;

    hash_map_node_student(short int k, short int v)
    {
        key = k;
        value = v;
        next = nullptr;
    }
};

class hash_map_student
{
private:
    vector<hash_map_node_student *> table; // vector of linked lists
    short int table_size;

    short int hash_function(short int key)
    {
        return key % table_size;
    }

public:
    hash_map_student(short int size = HASH_TABLE_SIZE)
    {
        table_size = size;
        table.resize(table_size, nullptr); // sab ko null karo
    }

    void insert(short int key, short int value)
    {
        short int index = hash_function(key);
        hash_map_node_student *new_node = new hash_map_node_student(key, value);

        if (table[index] == nullptr)
        {
            table[index] = new_node;
        }
        else
        {
            // separate chaining
            hash_map_node_student *current = table[index];
            while (current->next != nullptr)
            {
                current = current->next;
            }
            current->next = new_node;
        }
    }

    short int find(short int key)
    {
        short int index = hash_function(key);
        hash_map_node_student *current = table[index];

        // linked list traverse
        while (current != nullptr)
        {
            if (current->key == key)
            {
                return current->value;
            }
            current = current->next;
        }

        return -1;
    }

    void erase(short int key) // function to delete dta from hash map
    {
        short int index = hash_function(key);
        hash_map_node_student *current = table[index];
        hash_map_node_student *prev = nullptr;

        while (current != nullptr)
        {
            if (current->key == key)
            {
                if (prev == nullptr)
                {
                    table[index] = current->next;
                }
                else
                {
                    prev->next = current->next;
                }
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    void clear()
    {
        // sab linked lists delete
        for (short int i = 0; i < table_size; i++)
        {
            hash_map_node_student *current = table[i];
            while (current != nullptr)
            {
                hash_map_node_student *temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

    ~hash_map_student()
    {
        clear();
    }
};

//=============== HASH MAP FOR COURSE INDEX ==============
// yeh hash map course code ko unki position se map karega vector mein
// string keys ke liye alag hash function hai
class hash_map_node_course
{
public:
    string key; // course code
    short int value;
    hash_map_node_course *next;

    hash_map_node_course(string k, short int v)
    {
        key = k;
        value = v;
        next = nullptr;
    }
};

class hash_map_course
{
private:
    vector<hash_map_node_course *> table;
    short int table_size;

    short int hash_function(string key)
    {
        short int hash = 0;
        for (char c : key)
        {
            hash = (hash * 31 + c) % table_size; // any random num can be used
        }
        return hash;
    }

public:
    hash_map_course(short int size = HASH_TABLE_SIZE)
    {
        table_size = size;
        table.resize(table_size, nullptr);
    }

    void insert(string key, short int value)
    {
        short int index = hash_function(key);
        hash_map_node_course *new_node = new hash_map_node_course(key, value);

        if (table[index] == nullptr)
        {
            table[index] = new_node;
        }
        else
        {
            hash_map_node_course *current = table[index];
            while (current->next != nullptr)
            {
                current = current->next;
            }
            current->next = new_node;
        }
    }

    short int find(string key)
    {
        short int index = hash_function(key);
        hash_map_node_course *current = table[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                return current->value;
            }
            current = current->next;
        }

        return -1;
    }

    void erase(string key)
    {
        short int index = hash_function(key);
        hash_map_node_course *current = table[index];
        hash_map_node_course *prev = nullptr;

        while (current != nullptr)
        {
            if (current->key == key)
            {
                if (prev == nullptr)
                {
                    table[index] = current->next;
                }
                else
                {
                    prev->next = current->next;
                }
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    void clear()
    {
        for (short int i = 0; i < table_size; i++)
        {
            hash_map_node_course *current = table[i];
            while (current != nullptr)
            {
                hash_map_node_course *temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

    ~hash_map_course()
    {
        clear();
    }
};

//================= HASH MAP FOR PREREQUISITES =================
// yeh hash map course code ko uske prerequisites ki list se map karega
// ek course ke multiple prerequisites ho sakte hain isliye vector use kiya
class hash_map_node_prereq
{
public:
    string key;
    vector<string> values;
    hash_map_node_prereq *next;

    hash_map_node_prereq(string k)
    {
        key = k;
        next = nullptr;
    }
};

class hash_map_prereq
{
private:
    vector<hash_map_node_prereq *> table;
    short int table_size;

    short int hash_function(string key)
    {
        short int hash = 0;
        for (char c : key)
        {
            hash = (hash * 31 + c) % table_size;
        }
        return hash;
    }

public:
    hash_map_prereq(short int size = HASH_TABLE_SIZE)
    {
        table_size = size;
        table.resize(table_size, nullptr);
    }

    void insert(string key, string value)
    {
        short int index = hash_function(key);
        hash_map_node_prereq *current = table[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                current->values.push_back(value);
                return;
            }
            current = current->next;
        }

        // agar key nahi mili toh new entry
        hash_map_node_prereq *new_node = new hash_map_node_prereq(key);
        new_node->values.push_back(value);
        new_node->next = table[index];
        table[index] = new_node;
    }

    vector<string> *find(string key)
    {
        short int index = hash_function(key);
        hash_map_node_prereq *current = table[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                return &(current->values); // prerequisites ki return karo
            }
            current = current->next;
        }

        return nullptr; // null if not found
    }

    void erase(string key)
    {
        short int index = hash_function(key);
        hash_map_node_prereq *current = table[index];
        hash_map_node_prereq *prev = nullptr;

        while (current != nullptr)
        {
            if (current->key == key)
            {
                if (prev == nullptr)
                {
                    table[index] = current->next;
                }
                else
                {
                    prev->next = current->next;
                }
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    void clear()
    {
        for (short int i = 0; i < table_size; i++)
        {
            hash_map_node_prereq *current = table[i];
            while (current != nullptr)
            {
                hash_map_node_prereq *temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

    ~hash_map_prereq()
    {
        clear();
    }
};

//============== PRIORITY QUEUE IMPLEMENTATION ================
// yeh priority queue course popularity ranking ke liye use hogi
// higher enrollment count = higher priority
class priority_queue_node
{
public:
    short int priority; // store prior num
    string value;       // store course code
    priority_queue_node *next;

    priority_queue_node(short int p, string v)
    {
        priority = p;
        value = v;
        next = nullptr;
    }
};

class priority_queue
{
private:
    priority_queue_node *front;

public:
    priority_queue()
    {
        front = nullptr;
    }

    bool is_empty()
    {
        return front == nullptr;
    }

    void push(short int priority, string value)
    {
        priority_queue_node *new_node = new priority_queue_node(priority, value);

        // descending by priority
        if (front == nullptr || priority > front->priority)
        {
            new_node->next = front;
            front = new_node;
        }
        else
        {
            priority_queue_node *current = front;
            while (current->next != nullptr && current->next->priority >= priority)
            {
                current = current->next;
            }
            new_node->next = current->next;
            current->next = new_node;
        }
    }

    pair<short int, string> top()
    {
        if (front == nullptr)
        {
            return make_pair(0, "");
        }
        return make_pair(front->priority, front->value);
    }

    void pop()
    {
        if (front == nullptr)
        {
            return;
        }

        priority_queue_node *temp = front;
        front = front->next;
        delete temp;
    }

    void clear()
    {
        while (!is_empty())
        {
            pop();
        }
    }

    ~priority_queue()
    {
        clear();
    }
};

//============MAIN SYSTEM CLASS=======
// yeh class pure system ko manage karegi sab kuch isi class mein handle hoga

class university_system
{
private:
    vector<student> all_students;       // saare students ka collection
    vector<course> all_courses;         // saare courses ka collection
    hash_map_student student_index_map; // student id -> vector index mapping
    hash_map_course course_index_map;   // course code -> vector index mapping
    hash_map_prereq prerequisites;      // course prerequisites storage
    queue enrollment_requests;          // enrollment requests waiting list
    priority_queue course_popularity;   // courses sorted by enrollment count
    stack action_history;               // for undo functionality

public:
    university_system() : student_index_map(HASH_TABLE_SIZE), course_index_map(HASH_TABLE_SIZE), prerequisites(HASH_TABLE_SIZE)
    {
        // constructor
        load_all_data();
        update_popularity_ranking();
    }

    ~university_system()
    {
        save_all_data();
    }

    //============ STUDENT MANAGEMENT FUNCTIONS=====

    void add_new_student()
    {
        short int new_id;
        string new_name;

        cout << "\n=== ADD NEW STUDENT ===" << endl;
        cout << "enter student id (1-" << MAX_STUDENT_ID << "): ";
        cin >> new_id;

        // INPUT VALIDATION
        if (new_id <= 0 || new_id > MAX_STUDENT_ID)
        {
            cout << "ERROR: student id must be between 1 and " << MAX_STUDENT_ID << endl;
            return;
        }

        if (student_index_map.find(new_id) != -1)
        {
            cout << "ERROR: student id " << new_id << " already exists" << endl;
            return;
        }

        cout << "enter student name: ";
        cin.ignore();
        getline(cin, new_name);

        if (new_name.empty())
        {
            cout << "ERROR: student name cannot be empty" << endl;
            return;
        }

        student new_student(new_id, new_name);
        all_students.push_back(new_student);

        // hash map mein  add karo
        student_index_map.insert(new_id, all_students.size() - 1);

        cout << "SUCCESS: student '" << new_name << "' (ID: " << new_id << ") added successfully" << endl;
    }

    void load_students_from_file()
    {
        cout << "\n=== LOAD STUDENTS FROM FILE ===" << endl;
        ifstream file("students.txt");
        if (!file.is_open())
        {
            cout << "cannot open students.txt file " << endl;
            return;
        }

        // temporary vector to store loaded students
        vector<student> loaded_students;
        hash_map_student temp_student_map(HASH_TABLE_SIZE);

        string line;
        short int new_student_count = 0;
        short int duplicate_count = 0;
        short int error_count = 0;

        while (getline(file, line))
        {
            if (line.empty())
                continue;

            stringstream ss(line); // poori line ko stream bana0
            short int id;
            string name, courses_string, course;

            ss >> id; // reading that sentence word by word with your finger
            ss.ignore();

            if (id <= 0 || id > MAX_STUDENT_ID)
            {
                error_count++;
                continue;
            }

            if (student_index_map.find(id) != -1)
            {
                duplicate_count++;
                continue;
            }

            getline(ss, name, ';');

            student new_student(id, name);

            getline(ss, courses_string, ';');
            stringstream css(courses_string);

            while (css >> course)
                if (course != "0") // 0 ka matlab koi course nahi
                    new_student.completed.push_back(course);

            getline(ss, courses_string);
            stringstream ess(courses_string);

            while (ess >> course)
                if (course != "0")
                    new_student.enrolled.push_back(course);

            // temporary storage me add karo
            loaded_students.push_back(new_student);
            temp_student_map.insert(id, loaded_students.size() - 1);
            new_student_count++;
        }

        file.close();

        // CHECK FOR EMPTY FILE
        if (new_student_count == 0 && duplicate_count == 0 && error_count == 0)
        {
            cout << "WARNING: students.txt file is empty" << endl;
            return;
        }

        // Merge loaded students with existing students
        for (short int i = 0; i < loaded_students.size(); i++)
        {
            all_students.push_back(loaded_students[i]);
            student_index_map.insert(loaded_students[i].id, all_students.size() - 1);

            for (short int j = 0; j < loaded_students[i].enrolled.size(); j++)
            {
                string course_code = loaded_students[i].enrolled[j];
                short int course_pos = course_index_map.find(course_code);
                if (course_pos != -1)
                {
                    all_courses[course_pos].enrolled_count++;
                }
            }
        }

        cout << "SUCCESS: student data loaded from file" << endl;
        cout << "STATUS: new students added: " << new_student_count << endl;
        if (duplicate_count > 0)
        {
            cout << "WARNING: duplicate students skipped: " << duplicate_count << endl;
        }
        if (error_count > 0)
        {
            cout << "ERROR: invalid student records skipped: " << error_count << endl;
        }

        update_popularity_ranking();
    }

    void remove_student()
    {
        cout << "\n=== REMOVE STUDENT ===" << endl;
        short int student_id;
        cout << "enter student id to remove: ";
        cin >> student_id;

        short int position = student_index_map.find(student_id);
        if (position == -1)
        {
            cout << "ERROR: student with ID " << student_id << " not found" << endl;
            return;
        }

        string student_name = all_students[position].name;

        // jab student remove hota hai toh uska enrollment count bhi courses se hatana hai
        for (short int i = 0; i < all_students[position].enrolled.size(); i++)
        {
            string course_code = all_students[position].enrolled[i];
            short int course_pos = course_index_map.find(course_code);
            if (course_pos != -1)
            {
                all_courses[course_pos].enrolled_count--;
            }
        }

        all_students.erase(all_students.begin() + position);

        // hash map dobara build karo kyunki indexes change ho gaye hain
        rebuild_student_map();

        cout << "SUCCESS: student '" << student_name << "' (ID: " << student_id << ") removed successfully" << endl;
    }

    void find_student()
    {
        cout << "\n=== FIND STUDENT ===" << endl;
        short int student_id;
        cout << "enter student id to search: ";
        cin >> student_id;

        short int position = student_index_map.find(student_id);
        if (position == -1)
        {
            cout << "ERROR: student with ID " << student_id << " not found in system" << endl;
            return;
        }

        all_students[position].show_info();
    }

    void show_all_students()
    {
        if (all_students.empty())
        {
            cout << "\n=== ALL STUDENTS ===" << endl;
            cout << "SYSTEM STATUS: no students in the system" << endl;
            return;
        }

        cout << "\n=== ALL STUDENTS ===" << endl;
        cout << "SYSTEM STATUS: total students: " << all_students.size() << endl;

        for (short int i = 0; i < all_students.size(); i++)
        {
            cout << "\n--- student " << (i + 1) << " ---" << endl;
            all_students[i].show_info();
        }
    }
    //=========== COURSE MANAGEMENT FUNCTIONS=============

    void add_new_course()
    {
        cout << "\n=== ADD NEW COURSE ===" << endl;
        string new_code, new_title;
        short int seats;

        cout << "enter course code (e.g., CS101): ";
        cin >> new_code;

        // INPUT VALIDATION
        if (new_code.empty())
        {
            cout << "ERROR: course code cannot be empty" << endl;
            return;
        }

        if (course_index_map.find(new_code) != -1)
        {
            cout << "ERROR: course '" << new_code << "' already exists" << endl;
            return;
        }

        cout << "enter course title: ";
        cin.ignore();
        getline(cin, new_title);

        if (new_title.empty())
        {
            cout << "ERROR: course title cannot be empty" << endl;
            return;
        }

        cout << "enter maximum seats (1-" << MAX_COURSE_SEATS << "): ";
        cin >> seats;

        if (seats <= 0 || seats > MAX_COURSE_SEATS)
        {
            cout << "ERROR: maximum seats must be between 1 and " << MAX_COURSE_SEATS << endl;
            return;
        }

        course new_course(new_code, new_title, seats);
        all_courses.push_back(new_course);

        course_index_map.insert(new_code, all_courses.size() - 1);

        cout << "SUCCESS: course '" << new_title << "' (" << new_code << ") added with " << seats << " seats" << endl;
    }

    void remove_course()
    {
        cout << "\n=== REMOVE COURSE ===" << endl;
        string course_code;
        cout << "enter course code to remove: ";
        cin >> course_code;

        short int position = course_index_map.find(course_code);
        if (position == -1)
        {
            cout << "ERROR: course '" << course_code << "' not found in system" << endl;
            return;
        }

        string course_title = all_courses[position].title;
        short int enrolled_students = all_courses[position].enrolled_count;
        // remove course
        for (short int i = 0; i < all_students.size(); i++) // move through all students
        {
            vector<string> updated_enrollments;
            for (short int j = 0; j < all_students[i].enrolled.size(); j++)
            {
                if (all_students[i].enrolled[j] != course_code)
                {
                    updated_enrollments.push_back(all_students[i].enrolled[j]); // jo coure hatana us k ilawa sb
                }
            }
            all_students[i].enrolled = updated_enrollments;

            vector<string> updated_completed;
            for (short int j = 0; j < all_students[i].completed.size(); j++)
            {
                if (all_students[i].completed[j] != course_code)
                {
                    updated_completed.push_back(all_students[i].completed[j]);
                }
            }
            all_students[i].completed = updated_completed;
        }

        prerequisites.erase(course_code);

        all_courses.erase(all_courses.begin() + position);

        rebuild_course_map();

        cout << "SUCCESS: course '" << course_title << "' (" << course_code << ") removed" << endl;
        if (enrolled_students > 0)
        {
            cout << "WARNING: " << enrolled_students << " students were enrolled in this course" << endl;
        }
    }

    void show_all_courses()
    {
        if (all_courses.empty())
        {
            cout << "\n=== ALL COURSES ===" << endl;
            cout << "SYSTEM STATUS: no courses in the system" << endl;
            return;
        }

        cout << "\n=== ALL COURSES ===" << endl;
        cout << "SYSTEM STATUS: total courses: " << all_courses.size() << endl;

        for (short int i = 0; i < all_courses.size(); i++)
        {
            cout << "\n--- course " << (i + 1) << " ---" << endl;
            all_courses[i].show_info();
        }
    }
    //============PREREQUISITE FUNCTIONS============

    void add_prerequisite()
    {
        cout << "\n=== ADD PREREQUISITE ===" << endl;
        string course, prereq;

        cout << "enter main course code: ";
        cin >> course;

        cout << "enter prerequisite course code: ";
        cin >> prereq;

        // dono courses ka exist hona zaroori hai
        if (course_index_map.find(course) == -1)
        {
            cout << "ERROR: course '" << course << "' not found in system" << endl;
            return;
        }

        if (course_index_map.find(prereq) == -1)
        {
            cout << "ERROR: prerequisite course '" << prereq << "' not found in system" << endl;
            return;
        }

        if (course == prereq)
        {
            cout << "ERROR: a course cannot be its own prerequisite" << endl;
            return;
        }

        vector<string> *prereq_list = prerequisites.find(course);
        if (prereq_list != nullptr)
        {
            for (short int i = 0; i < prereq_list->size(); i++)
            {
                if ((*prereq_list)[i] == prereq)
                {
                    cout << "ERROR: prerequisite '" << prereq << "' already exists for course '" << course << "'" << endl;
                    return;
                }
            }
        }

        prerequisites.insert(course, prereq);
        cout << "SUCCESS: prerequisite '" << prereq << "' added for course '" << course << "'" << endl;
    }

    void show_prerequisites()
    {
        cout << "\n=== COURSE PREREQUISITES ===" << endl;

        if (all_courses.empty())
        {
            cout << "SYSTEM STATUS: no courses in the system" << endl;
            return;
        }

        bool found = false; // to chec if course has prereq
        short int total_prereqs = 0;

        for (short int i = 0; i < all_courses.size(); i++)
        {
            vector<string> *prereqs = prerequisites.find(all_courses[i].code);
            if (prereqs != nullptr && !prereqs->empty())
            {
                found = true;
                total_prereqs += prereqs->size();
                cout << "\n"
                     << all_courses[i].code << " requires: ";

                for (short int j = 0; j < prereqs->size(); j++)
                {
                    cout << (*prereqs)[j];
                    if (j != prereqs->size() - 1)
                    {
                        cout << ", ";
                    }
                }
                cout << endl;
            }
        }

        if (!found)
        {
            cout << "SYSTEM STATUS: no prerequisites defined for any course" << endl;
        }
        else
        {
            cout << "\nTOTAL: " << total_prereqs << " prerequisite relationships defined" << endl;
        }
    }

    // yeh check karega ki student course mein enroll ho sakta hai ya nahi
    bool can_enroll(short int student_id, string course_code)
    {
        if (student_index_map.find(student_id) == -1)
        {
            cout << "ERROR: student " << student_id << " not found" << endl;
            return false;
        }

        if (course_index_map.find(course_code) == -1)
        {
            cout << "ERROR: course " << course_code << " not found" << endl;
            return false;
        }

        short int student_pos = student_index_map.find(student_id);
        vector<string> completed_courses = all_students[student_pos].completed;

        // course ke prerequisites nikalo
        vector<string> *required_prereqs = prerequisites.find(course_code);
        if (required_prereqs == nullptr)
        {
            return true;
        }

        for (short int i = 0; i < required_prereqs->size(); i++)
        {
            string needed_course = (*required_prereqs)[i];
            bool has_course = false;

            for (short int j = 0; j < completed_courses.size(); j++)
            {
                if (completed_courses[j] == needed_course)
                {
                    has_course = true;
                    break;
                }
            }

            if (!has_course)
            {
                cout << "MISSING PREREQUISITE: student needs to complete '" << needed_course << "' first" << endl;
                return false; // agar ek bhi prerequisite missing hai toh enroll nahi kar sakta
            }
        }

        return true; // sab prerequisites complete kiye hain
    }

    // =============ENROLLMENT FUNCTIONS================

    void request_enrollment()
    {
        cout << "\n=== REQUEST ENROLLMENT ===" << endl;
        short int student_id;
        string course_code;

        cout << "enter student id: ";
        cin >> student_id;

        if (student_id <= 0 || student_id > MAX_STUDENT_ID)
        {
            cout << "ERROR: invalid student id" << endl;
            return;
        }

        cout << "enter course code: ";
        cin >> course_code;

        if (student_index_map.find(student_id) == -1)
        {
            cout << "ERROR: student " << student_id << " not found in system" << endl;
            return;
        }

        if (course_index_map.find(course_code) == -1)
        {
            cout << "ERROR: course " << course_code << " not found in system" << endl;
            return;
        }

        enrollment_requests.push(student_id, course_code);
        cout << "SUCCESS: enrollment request added to waiting list" << endl;
        cout << "STATUS: student " << student_id << " requested enrollment in " << course_code << endl;
    }

    void process_requests()
    {
        cout << "\n=== PROCESS ENROLLMENT REQUESTS ===" << endl;
        if (enrollment_requests.is_empty())
        {
            cout << "SYSTEM STATUS: no enrollment requests in waiting list" << endl;
            return;
        }

        short int processed_count = 0;
        short int failed_count = 0;

        while (!enrollment_requests.is_empty())
        {
            // queue se pehli request nikalo
            pair<short int, string> request = enrollment_requests.front_element();
            enrollment_requests.pop();

            short int student_id = request.first;
            string course_code = request.second;

            if (enroll_student(student_id, course_code))
            {
                processed_count++;
                // successful enrollment ko history mein save karo (undo ke liye)
                action_history.push(student_id, course_code);
            }
            else
            {
                failed_count++;
            }
        }

        // popularity ranking update
        update_popularity_ranking();
        cout << "PROCESSING COMPLETE:" << endl;
        cout << "SUCCESSFUL enrollments: " << processed_count << endl;
        if (failed_count > 0)
        {
            cout << "FAILED enrollments: " << failed_count << endl;
        }
    }

    // yeh function real mein student ko course mein enroll karega
    bool enroll_student(short int student_id, string course_code)
    {
        if (student_index_map.find(student_id) == -1)
        {
            cout << "ENROLLMENT ERROR: student " << student_id << " not found" << endl;
            return false;
        }

        if (course_index_map.find(course_code) == -1)
        {
            cout << "ENROLLMENT ERROR: course " << course_code << " not found" << endl;
            return false;
        }

        short int student_pos = student_index_map.find(student_id);
        short int course_pos = course_index_map.find(course_code);

        if (!can_enroll(student_id, course_code))
        {
            cout << "ENROLLMENT DENIED: student " << student_id << " doesn't meet prerequisites for " << course_code << endl;
            return false;
        }

        for (short int i = 0; i < all_students[student_pos].enrolled.size(); i++)
        {
            if (all_students[student_pos].enrolled[i] == course_code)
            {
                cout << "ENROLLMENT DENIED: student " << student_id << " already enrolled in " << course_code << endl;
                return false;
            }
        }

        if (all_courses[course_pos].enrolled_count >= all_courses[course_pos].max_seats)
        {
            cout << "ENROLLMENT DENIED: course " << course_code << " is full ("
                 << all_courses[course_pos].enrolled_count << "/" << all_courses[course_pos].max_seats << ")" << endl;
            return false;
        }

        all_students[student_pos].enrolled.push_back(course_code);
        all_courses[course_pos].enrolled_count++;

        cout << "ENROLLMENT SUCCESSFUL: student " << student_id
             << " enrolled in " << course_code << endl;
        cout << "COURSE STATUS: " << all_courses[course_pos].enrolled_count << "/"
             << all_courses[course_pos].max_seats << " seats filled" << endl;
        return true;
    }

    void complete_course()
    {
        cout << "\n=== MARK COURSE AS COMPLETED ===" << endl;
        short int student_id;
        string course_code;

        cout << "enter student id: ";
        cin >> student_id;

        if (student_id <= 0 || student_id > MAX_STUDENT_ID)
        {
            cout << "ERROR: invalid student id" << endl;
            return;
        }

        cout << "enter course code to mark complete: ";
        cin >> course_code;

        if (student_index_map.find(student_id) == -1)
        {
            cout << "ERROR: student " << student_id << " not found in system" << endl;
            return;
        }

        short int student_pos = student_index_map.find(student_id);

        bool found = false;
        vector<string> updated_enrollments;

        for (short int i = 0; i < all_students[student_pos].enrolled.size(); i++)
        {
            if (all_students[student_pos].enrolled[i] == course_code)
            {
                found = true;
            }
            else
            {
                updated_enrollments.push_back(all_students[student_pos].enrolled[i]);
            }
        }

        if (!found)
        {
            cout << "ERROR: student " << student_id << " is not enrolled in course " << course_code << endl;
            return;
        }

        all_students[student_pos].enrolled = updated_enrollments;
        all_students[student_pos].completed.push_back(course_code);

        // course ka enrollment count kam karo
        if (course_index_map.find(course_code) != -1)
        {
            short int course_pos = course_index_map.find(course_code);
            all_courses[course_pos].enrolled_count--;
        }

        update_popularity_ranking();
        cout << "SUCCESS: course " << course_code << " marked as completed for student " << student_id << endl;
    }

    //============ANALYTICS FUNCTIONS============

    void update_popularity_ranking()
    {
        course_popularity.clear(); // purani ranking clear karo

        // har course ko uske enrollment count ke saath priority queue mein daalo
        for (short int i = 0; i < all_courses.size(); i++)
        {
            course_popularity.push(all_courses[i].enrolled_count, all_courses[i].code);
        }
    }

    void show_popular_courses()
    {
        if (all_courses.empty())
        {
            cout << "\n=== MOST POPULAR COURSES ===" << endl;
            cout << "SYSTEM STATUS: no courses in the system" << endl;
            return;
        }

        cout << "\n=== MOST POPULAR COURSES ===" << endl;
        cout << "Showing top " << TOP_COURSES_COUNT << " courses by enrollment" << endl;

        // temporary queue banaye taki original queue disturb na ho
        priority_queue temp_queue = course_popularity;
        short int count = 0;

        // top courses show karo
        while (!temp_queue.is_empty() && count < TOP_COURSES_COUNT)
        {
            pair<short int, string> course_info = temp_queue.top();
            temp_queue.pop();

            short int pos = course_index_map.find(course_info.second);
            if (pos != -1)
            {
                cout << "\n"
                     << (count + 1) << ". " << all_courses[pos].code << " - "
                     << all_courses[pos].title << endl;
                cout << "   Enrollment: " << course_info.first << " students" << endl;
                cout << "   Capacity: " << all_courses[pos].enrolled_count << "/"
                     << all_courses[pos].max_seats << " seats ("
                     << (all_courses[pos].max_seats > 0 ? (all_courses[pos].enrolled_count * 100 / all_courses[pos].max_seats) : 0)
                     << "% full)" << endl;
                count++;
            }
        }

        if (count == 0)
        {
            cout << "SYSTEM STATUS: no courses have enrollments yet" << endl;
        }
    }

    void show_statistics()
    {
        cout << "\n=== SYSTEM STATISTICS ===" << endl;

        if (all_students.empty() && all_courses.empty())
        {
            cout << "SYSTEM STATUS: system is empty (no students or courses)" << endl;
            return;
        }

        short int total_enrollments = 0;
        short int total_capacity = 0;
        short int students_with_enrollments = 0;

        // sare courses ke enrollment count mix
        for (short int i = 0; i < all_courses.size(); i++)
        {
            total_enrollments += all_courses[i].enrolled_count;
            total_capacity += all_courses[i].max_seats;
        }

        // count students with current enrollments
        for (short int i = 0; i < all_students.size(); i++)
        {
            if (!all_students[i].enrolled.empty())
            {
                students_with_enrollments++;
            }
        }

        cout << "STUDENTS:" << endl;
        cout << "  Total students: " << all_students.size() << endl;
        cout << "  Students with enrollments: " << students_with_enrollments << endl;
        cout << "  Students without enrollments: " << (all_students.size() - students_with_enrollments) << endl;

        cout << "\nCOURSES:" << endl;
        cout << "  Total courses: " << all_courses.size() << endl;
        cout << "  Total enrollments: " << total_enrollments << endl;
        cout << "  Total capacity: " << total_capacity << " seats" << endl;

        if (total_capacity > 0)
        {
            cout << "  System utilization: " << (total_enrollments * 100 / total_capacity) << "%" << endl;
        }

        cout << "\nENROLLMENT REQUESTS:" << endl;
        cout << "  Note: Check 'Process Requests' menu to see pending requests" << endl;
    }

    //=============UNDO FUNCTIO=================
    // yeh function last enrollment action ko undo karega
    void undo_last_action()
    {
        cout << "\n=== UNDO LAST ENROLLMENT ===" << endl;
        if (action_history.is_empty())
        {
            cout << "SYSTEM STATUS: no enrollment actions to undo" << endl;
            return;
        }

        // stack se last action nikalo
        pair<short int, string> last_action = action_history.top_element();
        action_history.pop();

        short int student_id = last_action.first;
        string course_code = last_action.second;

        cout << "ATTEMPTING UNDO: student " << student_id << " from " << course_code << endl;

        if (student_index_map.find(student_id) != -1 &&
            course_index_map.find(course_code) != -1)
        {
            short int student_pos = student_index_map.find(student_id);
            short int course_pos = course_index_map.find(course_code);

            // student ke enrolled courses se course ko hatao
            vector<string> updated_enrollments;
            bool was_enrolled = false;
            for (short int i = 0; i < all_students[student_pos].enrolled.size(); i++)
            {
                if (all_students[student_pos].enrolled[i] != course_code)
                {
                    updated_enrollments.push_back(all_students[student_pos].enrolled[i]);
                }
                else
                {
                    was_enrolled = true;
                }
            }

            if (was_enrolled)
            {
                all_students[student_pos].enrolled = updated_enrollments;

                all_courses[course_pos].enrolled_count--;

                // popularity ranking update karo
                update_popularity_ranking();
                cout << "UNDO SUCCESSFUL: student " << student_id
                     << " removed from " << course_code << endl;
                cout << "COURSE STATUS: " << all_courses[course_pos].enrolled_count << "/"
                     << all_courses[course_pos].max_seats << " seats now filled" << endl;
            }
            else
            {
                cout << "UNDO FAILED: student was not enrolled in this course" << endl;
            }
        }
        else
        {
            cout << "UNDO FAILED: student or course no longer exists in system" << endl;
        }
    }
    //==============HELPER FUNCTIONS===============

    void rebuild_student_map()
    {
        student_index_map.clear();
        for (short int i = 0; i < all_students.size(); i++)
        {
            student_index_map.insert(all_students[i].id, i);
        }
    }

    void rebuild_course_map()
    {
        course_index_map.clear();
        for (short int i = 0; i < all_courses.size(); i++)
        {
            course_index_map.insert(all_courses[i].code, i);
        }
    }

    // ================= FILE HANDLING FUNCTIONS =================

    void load_all_data()
    {
        load_students();
        load_courses();
        load_prerequisites();
    }

    void load_students()
    {
        ifstream file("students.txt");
        if (!file.is_open())
        {
            cout << "students.txt file not found " << endl;
            return;
        }

        string line;
        short int loaded_count = 0;
        while (getline(file, line))
        {
            if (line.empty())
                continue;

            stringstream ss(line);
            short int id;
            string name;

            ss >> id;
            ss.ignore(); // semicolon ignore karo

            if (id <= 0 || id > MAX_STUDENT_ID)
            {
                continue; // skip invalid student id
            }

            getline(ss, name, ';');

            student new_student(id, name);

            // completed courses load karo
            string courses_string;
            getline(ss, courses_string, ';');
            stringstream css(courses_string);
            string course;

            while (css >> course)
            {
                if (course != "0")
                {
                    new_student.completed.push_back(course);
                }
            }

            // enrolled courses load karo
            getline(ss, courses_string);
            stringstream ess(courses_string);

            while (ess >> course)
            {
                if (course != "0")
                {
                    new_student.enrolled.push_back(course);
                }
            }

            all_students.push_back(new_student);
            student_index_map.insert(id, all_students.size() - 1);
            loaded_count++;
        }

        file.close();
        if (loaded_count > 0)
        {
            cout << "SYSTEM: loaded " << loaded_count << " students from file" << endl;
        }
    }

    void load_courses()
    {
        ifstream file("courses.txt");
        if (!file.is_open())
        {
            cout << "NOTE: courses.txt file not found (starting with empty course database)" << endl;
            return;
        }

        string line;
        short int loaded_count = 0;
        while (getline(file, line))
        {
            if (line.empty())
                continue;

            stringstream ss(line);
            string code, title;
            short int max_seats, enrolled_count;

            getline(ss, code, ';');
            getline(ss, title, ';');
            ss >> max_seats;
            ss.ignore();
            ss >> enrolled_count;

            if (max_seats <= 0 || max_seats > MAX_COURSE_SEATS)
            {
                continue; // skip invalid course
            }
            if (enrolled_count < 0 || enrolled_count > max_seats)
            {
                enrolled_count = 0;
            }

            course new_course(code, title, max_seats);
            new_course.enrolled_count = enrolled_count;

            all_courses.push_back(new_course);
            course_index_map.insert(code, all_courses.size() - 1);
            loaded_count++;
        }

        file.close();
        if (loaded_count > 0)
        {
            cout << "SYSTEM: loaded " << loaded_count << " courses from file" << endl;
        }
    }

    void load_prerequisites()
    {
        ifstream file("prerequisites.txt");
        if (!file.is_open())
        {
            cout << "NOTE: prerequisites.txt file not found (starting with no prerequisites)" << endl;
            return;
        }

        string line;
        short int loaded_count = 0;
        while (getline(file, line))
        {
            if (line.empty())
                continue;

            stringstream ss(line);
            string course, prereq;

            ss >> course >> prereq;

            prerequisites.insert(course, prereq);
            loaded_count++;
        }

        file.close();
        if (loaded_count > 0)
        {
            cout << "SYSTEM: loaded " << loaded_count << " prerequisites from file" << endl;
        }
    }

    void save_all_data()
    {
        cout << "\n=== SAVING SYSTEM DATA ===" << endl;
        save_students();
        save_courses();
        save_prerequisites();
        cout << "SYSTEM STATUS: all data saved successfully" << endl;
    }

    void save_students()
    {
        ofstream file("students.txt");
        if (!file.is_open())
        {
            cout << "ERROR: cannot open students.txt for saving" << endl;
            return;
        }

        // duplicate data save na ho isliye track karo konsi student id already save ho gayi hai
        vector<bool> saved_students(MAX_STUDENT_ID + 1, false);

        short int saved_count = 0;
        for (short int i = 0; i < all_students.size(); i++)
        {
            short int student_id = all_students[i].id;

            if (student_id <= 0 || student_id > MAX_STUDENT_ID)
            {
                continue;
            }

            // agar yeh student pehle se save ho chuk hai toh skip karo
            if (saved_students[student_id])
            {
                continue;
            }

            saved_students[student_id] = true;

            file << all_students[i].id << ";" << all_students[i].name << ";";

            // completed courses save karo
            if (all_students[i].completed.empty())
            {
                file << "0";
            }
            else
            {
                for (short int j = 0; j < all_students[i].completed.size(); j++)
                {
                    file << all_students[i].completed[j] << " ";
                }
            }
            file << ";";

            // enrolled courses save karo
            if (all_students[i].enrolled.empty())
            {
                file << "0";
            }
            else
            {
                for (short int j = 0; j < all_students[i].enrolled.size(); j++)
                {
                    file << all_students[i].enrolled[j] << " ";
                }
            }
            file << endl;
            saved_count++;
        }

        file.close();
        cout << "SAVED: " << saved_count << " students to file" << endl;
    }

    void save_courses()
    {
        ofstream file("courses.txt");
        if (!file.is_open())
        {
            cout << "ERROR: cannot open courses.txt for saving" << endl;
            return;
        }

        vector<bool> saved_courses(MAX_COURSES, false);
        short int saved_count = 0;

        for (short int i = 0; i < all_courses.size(); i++)
        {
            string course_code = all_courses[i].code;

            if (course_code.empty())
            {
                continue;
            }

            short int hash_val = 0;
            for (char c : course_code)
            {
                hash_val = (hash_val * 31 + c) % MAX_COURSES;
            }

            if (saved_courses[hash_val])
            {
                bool is_duplicate = false;
                for (short int j = 0; j < i; j++)
                {
                    if (all_courses[j].code == course_code)
                    {
                        is_duplicate = true;
                        break;
                    }
                }
                if (is_duplicate)
                    continue;
            }

            // mark karo ki yeh course save ho gaya hai
            saved_courses[hash_val] = true;

            short int max_seats = all_courses[i].max_seats;
            short int enrolled_count = all_courses[i].enrolled_count;

            if (max_seats <= 0)
                max_seats = 1;
            if (max_seats > MAX_COURSE_SEATS)
                max_seats = MAX_COURSE_SEATS;
            if (enrolled_count < 0)
                enrolled_count = 0;
            if (enrolled_count > max_seats)
                enrolled_count = max_seats;

            file << all_courses[i].code << ";" << all_courses[i].title << ";"
                 << max_seats << ";" << enrolled_count << endl;
            saved_count++;
        }

        file.close();
        cout << "SAVED: " << saved_count << " courses to file" << endl;
    }

    void save_prerequisites()
    {
        ofstream file("prerequisites.txt");
        if (!file.is_open())
        {
            cout << "ERROR: cannot open prerequisites.txt for saving" << endl;
            return;
        }

        // duplicate prerequisites ko save hone se rokne ke liye track karo
        vector<vector<bool>> saved_prereqs(MAX_PREREQS, vector<bool>(MAX_PREREQS, false));
        short int saved_count = 0;

        for (short int i = 0; i < all_courses.size(); i++)
        {
            vector<string> *prereqs = prerequisites.find(all_courses[i].code);
            if (prereqs != nullptr)
            {
                // course code ka simple hash nikalte hain
                short int course_hash = 0;
                for (char c : all_courses[i].code)
                {
                    course_hash = (course_hash * 31 + c) % MAX_PREREQS;
                }

                for (short int j = 0; j < prereqs->size(); j++)
                {
                    short int prereq_hash = 0;
                    for (char c : (*prereqs)[j])
                    {
                        prereq_hash = (prereq_hash * 31 + c) % MAX_PREREQS;
                    }

                    // check karo kya yeh prerequisite pehle se save ho chuka hai
                    if (!saved_prereqs[course_hash][prereq_hash])
                    {
                        file << all_courses[i].code << " " << (*prereqs)[j] << endl;
                        saved_prereqs[course_hash][prereq_hash] = true;
                        saved_count++;
                    }
                }
            }
        }

        file.close();
        cout << "SAVED: " << saved_count << " prerequisites to file" << endl;
    }
};

//============ MENU FUNCTIONS================

void show_student_menu(university_system &system)
{
    short int choice;

    do
    {
        cout << "\n=== STUDENT MANAGEMENT ===" << endl;
        cout << "1. add new student" << endl;
        cout << "2. remove student" << endl;
        cout << "3. find student by id" << endl;
        cout << "4. show all students" << endl;
        cout << "0. back to main menu" << endl;
        cout << "your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            system.add_new_student();
            break;
        case 2:
            system.remove_student();
            break;
        case 3:
            system.find_student();
            break;
        case 4:
            system.show_all_students();
            break;
        case 0:
            cout << "going back to main menu..." << endl;
            break;
        default:
            cout << "ERROR: invalid choice, please try again" << endl;
        }
    } while (choice != 0);
}

void show_course_menu(university_system &system)
{
    short int choice;

    do
    {
        cout << "\n=== COURSE MANAGEMENT ===" << endl;
        cout << "1. add new course" << endl;
        cout << "2. remove course" << endl;
        cout << "3. show all courses" << endl;
        cout << "0. back to main menu" << endl;
        cout << "your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            system.add_new_course();
            break;
        case 2:
            system.remove_course();
            break;
        case 3:
            system.show_all_courses();
            break;
        case 0:
            cout << "going back to main menu..." << endl;
            break;
        default:
            cout << "ERROR: invalid choice, please try again" << endl;
        }
    } while (choice != 0);
}

void show_prerequisite_menu(university_system &system)
{
    short int choice;

    do
    {
        cout << "\n=== PREREQUSITE MANAGEMENT ===" << endl;
        cout << "1. add prerequisite" << endl;
        cout << "2. show all prerequisites" << endl;
        cout << "3. check enrollment eligibility" << endl;
        cout << "0. back to main menu" << endl;
        cout << "your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            system.add_prerequisite();
            break;
        case 2:
            system.show_prerequisites();
            break;
        case 3:
        {
            short int student_id;
            string course_code;
            cout << "enter student id: ";
            cin >> student_id;
            cout << "enter course code: ";
            cin >> course_code;

            if (system.can_enroll(student_id, course_code))
            {
                cout << "ELIGIBILITY: student CAN enroll in this course" << endl;
            }
            else
            {
                cout << "ELIGIBILITY: student CANNOT enroll in this course" << endl;
            }
            break;
        }
        case 0:
            cout << "going back to main menu..." << endl;
            break;
        default:
            cout << "ERROR: invalid choice, please try again" << endl;
        }
    } while (choice != 0);
}

void show_enrollment_menu(university_system &system)
{
    short int choice;

    do
    {
        cout << "\n=== ENROLLMENT SYSTEM ===" << endl;
        cout << "1. request enrollment" << endl;
        cout << "2. process all requests" << endl;
        cout << "3. mark course as completed" << endl;
        cout << "0. back to main menu" << endl;
        cout << "your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            system.request_enrollment();
            break;
        case 2:
            system.process_requests();
            break;
        case 3:
            system.complete_course();
            break;
        case 0:
            cout << "going back to main menu..." << endl;
            break;
        default:
            cout << "ERROR: invalid choice, please try again" << endl;
        }
    } while (choice != 0);
}

void show_reports_menu(university_system &system)
{
    short int choice;

    do
    {
        cout << "\n=== REPORT & ANALYTICS ===" << endl;
        cout << "1. show popular courses" << endl;
        cout << "2. show system statistics" << endl;
        cout << "0. back to main menu" << endl;
        cout << "your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            system.show_popular_courses();
            break;
        case 2:
            system.show_statistics();
            break;
        case 0:
            cout << "going back to main menu..." << endl;
            break;
        default:
            cout << "ERROR: invalid choice, please try again" << endl;
        }
    } while (choice != 0);
}

//==========MAIN FUNCTION===============

int main()
{
    university_system system;
    short int main_choice;

    cout << "==========================================" << endl;
    cout << "  UNIVERSITY COURSE MANAGEMENT SYSTEM" << endl;
    cout << "==========================================" << endl;
    cout << "SYSTEM STATUS: system initialized successfully" << endl;

    do
    {
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1. student management" << endl;
        cout << "2. course management" << endl;
        cout << "3. prerequisite management" << endl;
        cout << "4. enrollment management" << endl;
        cout << "5. reports & analytics" << endl;
        cout << "6. undo last enrollment" << endl;
        cout << "7. load student data from file" << endl;
        cout << "0. exit program" << endl;
        cout << "your choice: ";
        cin >> main_choice;

        switch (main_choice)
        {
        case 1:
            show_student_menu(system);
            break;
        case 2:
            show_course_menu(system);
            break;
        case 3:
            show_prerequisite_menu(system);
            break;
        case 4:
            show_enrollment_menu(system);
            break;
        case 5:
            show_reports_menu(system);
            break;
        case 6:
            system.undo_last_action();
            break;
        case 7:
            system.load_students_from_file();
            break;
        case 0:
            cout << "saving all data and exiting... goodbye" << endl;
            break;
        default:
            cout << "ERROR: invalid choice please try again" << endl;
        }
    } while (main_choice != 0);

    return 0;
}