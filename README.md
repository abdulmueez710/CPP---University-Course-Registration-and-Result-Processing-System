# CPP---University-Course-Registration-and-Result-Processing-System
Scenario
I am required to build a University Course Registration and Result Processing System using
advanced pointer-based memory handling and user-defined data types.
The system will manage:
 Departments
 Courses
 Students
 Results
All records must be stored using dynamic memory structures.

Task 1: Type Design Using struct, union, enum, typedef
Design the following types:
Requirements
1. Create an enum named CourseType with values:
o THEORY
o LAB
o PROJECT
2. Create a union named ResultData containing:
o float percentage
o int gradePoint
o char letterGrade
3. Create a struct named Course containing:
o courseId (int)
o title (dynamic char array)
o creditHours (int)
o CourseType type
4. Create a struct named Student containing:
o rollNo (int)
o name (dynamic char array)
o numberOfCourses
o pointer to dynamically allocated Course array
o pointer to dynamically allocated ResultData array
5. Use typedef to create aliases for:
o Student
o Course
o ResultData

Task 2: Dynamic Memory Creation Using Pointer to Pointer
Write functions to dynamically create students and their courses using pointer to pointer.
Functions Required
void createStudents(Student** students, int count);
void allocateCourses(Student* students, int count);
Requirements
 Allocate memory for count students using pointer-to-pointer.
 For each student, dynamically allocate:
o name
o course array
o result array
 Take all input from user.
 Use dynamic char arrays for strings.

Task 3: 2D Dynamic Matrix Using Double Pointer
Create a function to allocate a 2D marks matrix using int**.
Each row represents a student and each column represents a course score.
Functions
int** createMarksMatrix(int students, int courses);
void inputMarks(int** matrix, int students, int courses);
void displayMarks(int** matrix, int students, int courses);
void freeMarksMatrix(int** matrix, int students);
Requirements
 Use double pointer allocation (row-wise allocation).
 Demonstrate memory release correctly.

Task 4: Result Processing Using Union Logic
Use the union ResultData differently depending on course type:
 THEORY → store percentage
 LAB → store gradePoint
 PROJECT → store letterGrade
Requirements
 Write a function that fills union values based on enum type.
 Write a display function that prints correct field depending on type.

Task 5: Pointer-Based Search and Update Operations
Implement pointer-only traversal functions:
Functions
Student* findStudent(Student* students, int count, int rollNo);
void updateCourseTitle(Student* s, int index, const char* newTitle);
Requirements
 No array indexing, use pointer arithmetic only.
 Update course title using dynamic memory reallocation.

Task 6: Deep Copy Implementation
Write a function that performs a deep copy of a Student record.
Student deepCopyStudent(const Student* s);
Requirements
 Allocate new memory for all dynamic fields.
 Ensure copied student is independent of original.

Task 7: Memory Audit & Destructor Function
Write a cleanup function:
void destroyStudents(Student* students, int count);
Requirements
 Free every allocated block.
 No memory leaks allowed.
 Proper nested delete order.

Task 8: Analytical Questions
Answer in comments inside your code file:
1. Why is deep copy necessary when structs contain pointers?
2. Explain why union saves memory compared to struct.
3. When is pointer-to-pointer required instead of pointer?
4. Why is int** not always compatible with int[][N]?
5. List three common causes of memory leaks.
