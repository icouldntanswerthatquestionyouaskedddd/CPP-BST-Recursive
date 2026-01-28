/**Program #: Project 4
 * Creator: Novia Weng
 * Due Date: 11.24.2025
 * Class: CS260
 * Purpose: This program is an implementation of a binary search tree, with recursive implementations of all operations on the tree. The binary search tree keeps track of student information which includes their program of study, name, unique 8-digit G#, and academic standing (5 levels ranging from Unacceptable to Outstanding). Users and display a list of all students sorted by G#, retrieve the information about any student with a given G#, add a student, remove a particular student based on G#, remove all students in a particular program, and monitor the performance of the tree by viewing the tree height and the number of items in the tree. At the start of the program, test data stored in a file called "students.txt" is loaded into the program, with all students in the file added to the tree. At the end of the program, the final sorted list of students is written to a file called "studenttreeoutput.txt" which is created if it does not already exist. This program utilizes different traversal styles to perform operations (i.e. inorder, preorder, postorder).
 *
 * This is the Student.cpp module. It contains the function implementations for all the public and private member functions of the Student class, which stores all the information for a student including program name, student name, G#, and academic standing. It also contains the constructor and destructor implementations.
 * **/


#include "Student.h"
#include <cstring>
#include <iostream>
#include <fstream>

using namespace std;

Student::Student() //Constructor for the Student object. Sets all pointers to null and initializes the academic standing and gnumber.
{
	programname = nullptr;
	studentname = nullptr;
	standing = 0;
	gnumber = 0;
}

Student::~Student() //Destructor for the Student object. Deallocates all string pointers and sets them to null.
{
	delete [] programname;
	programname = nullptr;
	delete [] studentname;
	studentname = nullptr;
}

bool Student::display() //Prints the information for this particular Student. Returns true when completed.
{
	cout << programname << "\t" << studentname << "\tG" << gnumber << "\t";
        if (standing == 1)
	{
		cout << "Unacceptable" << endl;
	}
	else if (standing == 2)
	{
		cout << "Needs improvement" << endl;
	}
	else if (standing == 3)
	{
		cout << "Meets expectations" << endl;
	}
	else if (standing == 4)
	{
		cout << "Exceeds expectations" << endl;
	}
	else if (standing == 5)
	{
		cout << "Outstanding" << endl;
	}
	return true;
}

bool Student::writefile(ofstream & file) //Writes the information for this particular Student to a specified file (the file argument). Returns true when completed.
{
	file << programname << "\t" << studentname << "\tG" << gnumber << "\t";
        if (standing == 1)
	{
		file << "Unacceptable" << endl;
	}
	else if (standing == 2)
	{
		file << "Needs improvement" << endl;
	}
	else if (standing == 3)
	{
		file << "Meets expectations" << endl;
	}
	else if (standing == 4)
	{
		file << "Exceeds expectations" << endl;
	}
	else if (standing == 5)
	{
		file << "Outstanding" << endl;
	}
	return true;

}

bool Student::setpname(char * pname) //Sets the program name of this Student to a given program name pname. Returns true when completed.
{
	programname = pname;
	return true;
}

bool Student::setgnumber(int gnum) //Sets the G# of this Student to a given G# gnum. Returns true when completed.
{
	gnumber = gnum;
	return true;
}

bool Student::setsname(char * sname) //Sets the student name of this Student to a given student name sname. Returns true when completed.
{
	studentname = sname;
	return true;
}

bool Student::setstanding(int s) //Sets the academic standing of this Student to a given standing s. Returns true when completed.
{
	standing = s;
	return true;
}

int Student::getgnum() const //Returns this Student's gnumber as a constant.
{
	return gnumber;
}

int Student::getstanding() const //Returns this Student's academic standing as a constant.
{
	return standing;
}

char * Student::getpname() const //Returns this Student's program name as a constant.
{
	return programname;
}
