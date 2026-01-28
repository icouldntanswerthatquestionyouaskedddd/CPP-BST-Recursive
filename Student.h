/**Program #: Project 4
 * Creator: Novia Weng
 * Due Date: 11.24.2025
 * Class: CS260
 * Purpose: This program is an implementation of a binary search tree, with recursive implementations of all operations on the tree. The binary search tree keeps track of student information which includes their program of study, name, unique 8-digit G#, and academic standing (5 levels ranging from Unacceptable to Outstanding). Users and display a list of all students sorted by G#, retrieve the information about any student with a given G#, add a student, remove a particular student based on G#, remove all students in a particular program, and monitor the performance of the tree by viewing the tree height and the number of items in the tree. At the start of the program, test data stored in a file called "students.txt" is loaded into the program, with all students in the file added to the tree. At the end of the program, the final sorted list of students is written to a file called "studenttreeoutput.txt" which is created if it does not already exist. This program utilizes different traversal styles to perform operations (i.e. inorder, preorder, postorder).
 *
 * This is the StudentTree.h module. It contains the function declarations for all functions of the Student class, as well as instantiations for all of its private data members, used to keep track of the student's program name, student name, academic standing, and G#.
 * **/


#ifndef _STUDENT_
#define _STUDENT_

#include <cstring>
#include <fstream>

class Student
{
	public:
		Student();
		~Student();
		bool display();
		bool setpname(char * pname);
		bool setgnumber(int gnum);
		bool setsname(char * sname);
		bool setstanding(int s);
		int getgnum() const;
		int getstanding() const;
		char * getpname() const;
		bool writefile(std::ofstream & file);

	private:
		char * programname;
		char * studentname;
		int standing;
		int gnumber;
};

#endif // _STUDENT_
