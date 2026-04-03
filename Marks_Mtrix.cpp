//#include<iostream>
//using namespace std;
//
//int** createMarksMatrix(int students, int courses);
//void inputMarks(int** matrix, int students, int courses);
//void displayMarks(int** matrix, int students, int courses);
//void freeMarksMatrix(int** matrix, int students);
//
//int main()
//{
//	int totalStudents, totalCourses;
//	cout << "Enter total number of students: ";
//	cin >> totalStudents;
//	cout << "Enter total number of courses: ";
//	cin >> totalCourses;
//	int** matrix = createMarksMatrix(totalStudents, totalCourses);
//	inputMarks(matrix, totalStudents, totalCourses);
//	displayMarks(matrix, totalStudents, totalCourses);
//	freeMarksMatrix(matrix, totalStudents);
//	return 0;
//}
//
//int** createMarksMatrix(int students, int courses)
//{
//	int** matrix = new int* [students];
//	for (int i = 0; i < students; i++)
//	{
//		matrix[i] = new int[courses];
//	}
//	return matrix;
//}
//
//void inputMarks(int** matrix, int students, int courses)
//{
//	cout << "\n";
//	for (int i = 0; i < students; i++)
//	{
//		for (int j = 0; j < courses; j++)
//		{
//			cout << "Enter marks for Student " << (i + 1) << ", Course " << (j + 1) << ": ";
//			cin >> *(*(matrix + i) + j);
//		}
//		cout << "\n";
//	}
//}
//
//void displayMarks(int** matrix, int students, int courses)
//{
//	cout << "\nStudent \tMarks\n";
//	for (int i = 0; i < students; i++)
//	{
//		cout << (i + 1) << "\t\t";
//
//		for (int j = 0; j < courses; j++)
//		{
//			cout << *(*(matrix + i) + j) << "\t";
//		}
//		cout << "\n";
//	}
//}
//
//void freeMarksMatrix(int** matrix, int students)
//{
//	for (int i = 0; i < students; i++)
//	{
//		delete[] matrix[i];
//	}
//	delete[] matrix;
//}
