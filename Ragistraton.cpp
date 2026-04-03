#include <iostream>
using namespace std;

// -------------TASK 1-------------
enum CourseType
{
    THEORY,
    LAB,
    PROJECT
};

typedef union ResultData
{
    float percentage;
    int gradePoints;
    char letterGrade;
} result;

typedef struct Course
{
    int courseID;
    char* title;
    int creditHourse;
    CourseType type;
    result* results; // To store Result of each course
} course;

typedef struct Student
{
    int rollNo;
    char* name;
    int numberOfCourses;
    course* courses;
} student;

// Functions Prototype
void createStudents(student** students, int count);
void allocateCourses(student* students, int count);

void fillResult(student* s, int count, result* res);
void displayResult(student* s, int count);

Student* findStudent(Student* students, int count, int rollNo);
void updateCourseTitle(Student* s, int index, const char* newTitle);

Student deepCopyStudent(const Student* s);
void displayCopiedStudent(const student* s);
void destroyStudent(Student* students, int count);

int main()
{
    int totalStudents;
    cout << "Enter total number of students: ";
    cin >> totalStudents;

    student* students = nullptr;
    createStudents(&students, totalStudents);

    fillResult(students, totalStudents, students->courses->results);
    displayResult(students, totalStudents);


    // TASK 5

    int rollNo;
    cout << "\nEnter the roll number you want to find: ";
    cin >> rollNo;

    student* found = findStudent(students,totalStudents, rollNo);
    if (found != nullptr)
    {
        while (1)
        {
            int ID;
            cout << "\nEnter the course ID You want to edit: ";
            cin >> ID;

            int index = 0;
            // To find the index of that Course
            for (int i = 0; i < found->numberOfCourses; i++)
            {
                if (ID == (*(found->courses + i)).courseID)
                {
                    index = i;
                    break;
                }
            }
            if (ID == (*(found->courses + index)).courseID)
            {
                cout << "ID Found!\n";
                updateCourseTitle(found, index, "New Title");
                break;
            }
            else
                cout << "ID Not Found! Try Again\n";
        }
    }

    student copiedStudent = deepCopyStudent(found);
    displayCopiedStudent(&copiedStudent); 

	destroyStudent(students, totalStudents);

    return 0;
}

void createStudents(student** students, int count)
{
	*students = new student[count];

    for (int i = 0; i < count; i++)
    {
		student& s = (*students)[i];
        s.name = new char[100];

        // Taking Name of students
		cout << "\nEnter name for student " << (i + 1) << ": ";
        cin.ignore(1000, '\n');
        cin.getline(s.name, 100);

        // Taking Roll number
        cout << "Enter Roll Number: ";
        cin >> s.rollNo;
        // Taking number of courses
        cout << "Enter number of courses: ";
        cin >> s.numberOfCourses;

        s.courses = new course[s.numberOfCourses];
      //  s.results = new result[s.numberOfCourses];

        allocateCourses(&s, s.numberOfCourses);


    }

}
void allocateCourses(student* students, int count)
{
    // Getting Course details
    for (int j = 0; j < count; j++)
    {
        cout << "\nEnter course ID of Course " << j + 1 << " : ";
        cin >> students->courses[j].courseID;

        students->courses[j].title = new char[50];
        cout << "Enter Course title: ";
        cin.ignore(1000, '\n');
        cin.getline(students->courses[j].title, 50);

        cout << "Enter Credit Hours of Course " << j + 1 << " : ";
        cin >> students->courses[j].creditHourse;

        // Taking Course Type with validation
        while (1)
        {
            int type;
            cout << "Enter Course Type (0-Theory, 1-Lab, 2-Project): ";
            cin >> type;

            if (cin.fail())
            {
                cin.clear();            // remove fail state
                cin.ignore(1000, '\n'); // discard bad input
                cout << "Invalid input! Enter a number.\n";
                continue;
            }

            if (type == 0) {
                students->courses[j].type = THEORY;
                break;
            }
            else if (type == 1) {
                students->courses[j].type = LAB;
                break;
            }
            else if (type == 2) {
                students->courses[j].type = PROJECT;
                break;
            }
            else {
                cout << "Invalid Course Type!" << endl;
            }
        }
    }
}

void fillResult(student* s, int count, result* res)
{

    for (int i = 0; i < count; i++)
    {
        cout << "\nStudent " << s[i].rollNo << "\n";
        for (int j = 0; j < s[i].numberOfCourses; j++)
        {
            s[i].courses[j].results = new result; 
            CourseType& type = s[i].courses[j].type; // Alias for easy readability

            cout << "Course: " << s[i].courses[j].courseID << "\n";

            if (type == 0)
            {
                cout << "Enter the percentage: ";
                //cin >> (*(s + i)).(courses + j).results->percentage;
                cin >> s[i].courses[j].results->percentage;
            }
            else if (type == 1)
            {
                cout << "Enter the Grade Points: ";
                //cin >> (*(s + i)).results->gradePoints;
                cin >> s[i].courses[j].results->gradePoints;
            }
            else if (type == 2)
            {
                cout << "Enter the Grade Letter: ";
                //cin >> (*(s + i)).results->letterGrade;
                cin >> s[i].courses[j].results->letterGrade;
            }
        }
    }
}
void displayResult(student* s, int count)
{
    cout << "\nStudent\t" << "\tCourses (Ascending Order)\n";

    for (int i = 0; i < count; i++)
    {
        cout << s[i].rollNo;
        for (int j = 0; j < s[i].numberOfCourses; j++)
        {
            //cout << "\t" << (*(s + i)).results;
            CourseType& type = s[i].courses[j].type; // Alias for easy readability

            if (type == 0)
            {
                //cin >> (*(s + i)).(courses + j).results->percentage;
                cout << "\t\t" << s[i].courses[j].results->percentage;
            }
            else if (type == 1)
            {
                //cin >> (*(s + i)).results->gradePoints;
                cout << "\t\t" << s[i].courses[j].results->gradePoints;
            }
            else if (type == 2)
            {
                //cin >> (*(s + i)).results->letterGrade;
                cout << "\t\t" << s[i].courses[j].results->letterGrade;
            }

        }
        cout << endl;
    }
}  

Student* findStudent(Student* students, int count, int rollNo)
{
    for (int i = 0; i < count; i++)
    {
        if (rollNo == (*(students + i)).rollNo)
        {
            cout << "Student Found! " << (*(students + i)).name;
            return (students + i);
        }
    }
    cout << "Student not found!\n";
    return nullptr;
}
void updateCourseTitle(Student* s, int index, const char* newTitle)
{
    course* c = s->courses + index;
    delete[] c->title;

    // To find the length of the new title
    int length = 0;
    while (*(newTitle + length) != '\0') { length++; }
    c->title = new char[length + 1];
    for (int i = 0; i < length; i++)
    {
        *(c->title + i) = *(newTitle + i);
    }

    *(c->title + length) = '\0';
}

Student deepCopyStudent(const Student* s)
{

    student copy;

    copy.rollNo = s->rollNo;
    // Deep Copy of Name
    int nameLength = 0;
    while (*(s->name + nameLength) != '\0') { nameLength++; }
    copy.name = new char[nameLength + 1];

    for (int i = 0; i < nameLength; i++)
    {
        copy.name[i] = s->name[i];
    }
    copy.name[nameLength] = '\0';
    copy.numberOfCourses = s->numberOfCourses;
    // Deep Copy of Courses
    copy.courses = new course[copy.numberOfCourses];

    for (int i = 0; i < copy.numberOfCourses; i++)
    {
        copy.courses[i].courseID = s->courses[i].courseID;
        copy.courses[i].creditHourse = s->courses[i].creditHourse;
        copy.courses[i].type = s->courses[i].type;
        // Deep Copy of Course Title
        int titleLength = 0;
        while (*(s->courses[i].title + titleLength) != '\0') { titleLength++; }
        copy.courses[i].title = new char[titleLength + 1];

        for (int j = 0; j < titleLength; j++)
        {
            copy.courses[i].title[j] = s->courses[i].title[j];
        }
        copy.courses[i].title[titleLength] = '\0';
        // Deep Copy of Results
        copy.courses[i].results = new result;

        *(copy.courses[i].results) = *(s->courses[i].results);
    }
	return copy; // Returning the pointer make easy to delete
    
} 

void displayCopiedStudent(const student* s)
{
    if (s == nullptr)
        return;

	cout << "\nCopied Student Details:\n";

    cout << "Roll No: " << s->rollNo << endl;
    cout << "Name: " << s->name << endl;
    cout << "Number of Courses: " << s->numberOfCourses << endl;

    for (int i = 0; i < s->numberOfCourses; i++)
    {
        cout << "\nCourse " << i + 1 << " Details:\n";

        cout << "Course ID: " << s->courses[i].courseID << endl;
        cout << "Title: " << s->courses[i].title << endl;
        cout << "Credit Hours: " << s->courses[i].creditHourse << endl;

        cout << "Type: ";
        if (s->courses[i].type == THEORY)
            cout << "THEORY\n";
        else if (s->courses[i].type == LAB)
            cout << "LAB\n";
        else
            cout << "PROJECT\n";

        cout << "Result: ";
        if (s->courses[i].type == THEORY)
            cout << s->courses[i].results->percentage << endl;
        else if (s->courses[i].type == LAB)
            cout << s->courses[i].results->gradePoints << endl;
        else
            cout << s->courses[i].results->letterGrade << endl;
    }

    cout << "\n";
}


void destroyStudent(Student* students, int count)
{
        for (int i = 0; i < count; i++)
    {
        delete[] students[i].name;
        for (int j = 0; j < students[i].numberOfCourses; j++)
        {
            delete[] students[i].courses[j].title;
            delete students[i].courses[j].results;
        }
        delete[] students[i].courses;
    }
    delete[] students;
}

/*
========================= TASK 8 =========================

1) Why is deep copy necessary when structs contain pointers?

Deep copy is necessary when a struct contains pointers because
a shallow copy only copies the pointer addresses, not the actual
data stored in dynamic memory.

If two objects share the same pointer (after shallow copy),
modifying one object will also affect the other. Also, deleting
one object will make the other pointer dangling.

Deep copy allocates new memory and copies the actual data,
ensuring both objects are independent.


2) Explain why union saves memory compared to struct.

A union stores all its members in the same memory location.
Only one member can hold a value at a time.

The size of a union is equal to the size of its largest member.

In contrast, a struct allocates separate memory for each member,
so its size is the sum of all members.

Therefore, union saves memory when only one value is needed
at a time (like storing percentage OR gradePoint OR letterGrade).



3) When is pointer-to-pointer required instead of pointer?

Pointer-to-pointer (double pointer) is required when:

- We need to modify the original pointer inside a function.
- We want to dynamically allocate memory inside a function
  and reflect that allocation in the calling function.
- We are creating 2D dynamic arrays (like int**).

Example:
createStudents(Student** students, int count);

Here double pointer allows the function to allocate memory
for students and update the original pointer in main.



4) Why is int** not always compatible with int[][N]?

int** represents a pointer to a pointer (dynamic 2D array),
where each row can be allocated separately.

int[][N] represents a fixed-size 2D array stored in contiguous memory.

Memory layout of both is different:

- int** → separate allocations for each row
- int[][N] → single continuous memory block

Because of different memory structures, they are not always compatible.



5) List three common causes of memory leaks.

1. Forgetting to call delete or delete[] after using new.
2. Losing the pointer reference to allocated memory.
   (Example: assigning a new address without deleting old one)
3. Returning dynamically allocated memory incorrectly
   without freeing it later.

Memory leaks cause heap memory to remain occupied even
after it is no longer needed.


*/
