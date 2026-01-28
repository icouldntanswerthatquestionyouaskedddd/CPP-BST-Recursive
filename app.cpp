/**Program #: Project 4
 * Creator: Novia Weng
 * Due Date: 11.24.2025
 * Class: CS260
 * Purpose: This program is an implementation of a binary search tree, with recursive implementations of all operations on the tree. The binary search tree keeps track of student information which includes their program of study, name, unique 8-digit G#, and academic standing (5 levels ranging from Unacceptable to Outstanding). Users and display a list of all students sorted by G#, retrieve the information about any student with a given G#, add a student, remove a particular student based on G#, remove all students in a particular program, and monitor the performance of the tree by viewing the tree height and the number of items in the tree. At the start of the program, test data stored in a file called "students.txt" is loaded into the program, with all students in the file added to the tree. At the end of the program, the final sorted list of students is written to a file called "studenttreeoutput.txt" which is created if it does not already exist. This program utilizes different traversal styles to perform operations (i.e. inorder, preorder, postorder).
 *
 * This is the app.cpp module. It is the client program in which all input operations are performed and error messages are handled. The main function takes care of user input and the user interface for the program, and the StudentTree object used in the program is created (and deleted) here. In addition to the main function, this module also contains the readfile function, which reads in test data from a file called "students.txt" and updates the StudentTree created in the main function with this data.
 * **/


#include <cstring>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include "StudentTree.h"
#include "Student.h"

using namespace std;

bool readfile(StudentTree * & studenttree); //See function definition below main()

int main() //Main function that processes user commands and manages the user interface. Returns 0 when the program quits. The StudentTree object used in the program is created here.
{
	StudentTree * studenttree = new StudentTree();
	int choice = 0;

	cout << "Welcome!" << endl;

	cout << "Reading in student data from file \"students.txt\"..." << endl;
	bool tryread = readfile(studenttree); //Read in the test file, students.txt
	cout << "Test data loaded." << endl;

	while (choice != 7) //While the user does not want to quit
	{
		cout << "Please enter the number corresponding to the action you wish to perform on your student tree:" << endl << "1: Add a new student" << endl << "2: Retrieve information about a student" << endl << "3: Remove a student" << endl << "4: Remove all students in a program" << endl << "5: Display all students in the table" << endl << "6: Monitor tree performance (view height and number of items)" << endl << "7: Quit" << endl;
		cin >> choice;
		cin.get();
		if (choice == 7) //When quitting, delete the student tree created at the start of the program
		{
			cout << "Goodbye!" << endl;
			cout << "Writing student tree to \"studenttreeoutput.txt\"..." << endl;
			bool trywrite = studenttree->writefile(); //Write the current student tree to an output file called "studenttreeoutput.txt" (the function will create it if the file does not exist)
			cout << "Table written." << endl;
			delete studenttree;
			studenttree = nullptr;
			cout << "Quitting..." << endl;
		}
		else if (choice == 1) //Add a new student
		{
			char temppname[100];
			int plength;
			char tempsname[100];
			int slength;
			int gnumber;
			int standing;
			cout << "Please enter the name of the student's program (e.g. Computer Science)." << endl;
			cin.get(temppname, 100);
			cin.get();
			plength = strlen(temppname);
			char * pname = new char[plength + 1];
			strcpy(pname, temppname);
			cout << "Please enter the student's G# (the 'G' is already supplied)." << endl;
			cout << "G";
			cin >> gnumber;
			cin.get();
			cout << "Please enter the student's full name (e.g. Ada Lovelace)." << endl;
			cin.get(tempsname, 100);
			slength = strlen(tempsname);
			char * sname = new char[slength + 1];
			strcpy(sname, tempsname);
			cout << "Please enter the number that corresponds to the student's academic standing." << endl << "1: Unacceptable" << endl << "2: Needs improvement" << endl << "3: Meets expectations" << endl << "4: Exceeds expectations" << endl << "5: Outstanding" << endl;
			cin >> standing;
			bool tryadd = studenttree->add(pname, gnumber, sname, standing);
			if (tryadd)
			{
				cout << "Successfully added new student to the tree!" << endl;
			}
		}
		else if (choice == 2) //Retrieve information about a student
		{
			cout << "Please enter the G# of the student you wish to display information for (the G is provided)." << endl;
			Student * foundstudent[1]; //Only one match is possible, so a temporary array of size 1 is used
			int gnumber;
			cout << "G";
			cin >> gnumber;
			cin.get();
			cout << "Retrieving student with G# G" << gnumber << "..." << endl;
			if (studenttree->retrieve(gnumber, foundstudent))
			{
				cout << "Found match! Printing student information..." << endl;
				bool trystudentdisplay = (foundstudent[0])->display();
			}
			else
			{
				cout << "Could not find student with G# G" << gnumber << "." << endl;
			}
		}
		else if (choice == 3) //Remove a student
		{
			cout << "Please enter the G# of the student you wish to remove (the G is provided)." << endl;
			int gnumber;
			cout << "G";
			cin >> gnumber;
			cin.get();
			bool tryremove = studenttree->gremove(gnumber);
			if (tryremove)
			{
				cout << "Successfully deleted the student with G# " << gnumber << "!" << endl;
			}
			else
			{
				cout << "No student with G# G" << gnumber << " found." << endl;
			}
		}
		else if (choice == 4) //Remove all students from a given program
		{
			cout << "Please enter the name of the program from which you wish to delete all students (e.g. Computer Science)." << endl;
			char pname[100];
			cin.get(pname, 100);
			cin.get();
			bool trypremove = studenttree->premove(pname);
			if (trypremove)
			{
				cout << "Successfully removed all " << pname << "  students!" << endl;
			}
			else
			{
				cout << "No students found for \"" << pname << "\" program." << endl;
			}
		}
		else if (choice == 5) //Display all students in the table
		{
			cout << "Displaying the full list of students, sorted by G#..." << endl;
			if (studenttree->display())
			{
				cout << "Display completed." << endl;
			}
		}
		else if (choice == 6) //Monitor tree performance
		{
			cout << "Displaying tree performance information..." << endl;
			bool trymonitor = studenttree->monitor();
		}
		cin.clear();
	}
	return 0;
}

bool readfile(StudentTree * & studenttree) //Reads in student data from file "students.txt" and adds these students to the StudentTree. Format is program_name;gnumber;student_name;standing (e.g. Computer Science;G00000000;Ada Lovelace;Outstanding) separated by line breaks. Since the StudentTree created in the main function must be modified for this, it is passed in by reference as a parameter. When completed, returns false if no students were added and true otherwise.
{
	bool tryadd = false;
	fstream file("students.txt");
	char temppname[100];
	int plength;
	char tempsname[100];
	int slength;
	int gnumber;
	char tempstanding[100];
	int standing;
	file.get(temppname, 100, ';'); //Try reading once
	while (!file.eof())
	{
		plength = strlen(temppname);
		char * pname = new char[plength + 1];
		strcpy(pname, temppname);
		file.get(); //Remove ';'
		file.get(); //Remove 'G'
		file >> gnumber;
		file.get(); //Remove ';'
		file.get(tempsname, 100, ';');
		slength = strlen(tempsname);
		char * sname = new char[slength + 1];
		strcpy(sname, tempsname);
		file.get(); //Remove ";"
		file.get(tempstanding, 100, '\n'); //Get the word for academic standing
		//then set the corresponding int
		if (strcmp(tempstanding, "Unacceptable") == 0)
		{
			standing = 1;
		}
		if (strcmp(tempstanding, "Needs improvement") == 0)
		{
			standing = 2;
		}
		if (strcmp(tempstanding, "Meets expectations") == 0)
		{
			standing = 3;
		}
		if (strcmp(tempstanding, "Exceeds expectations") == 0)
		{
			standing = 4;
		}
		if (strcmp(tempstanding, "Outstanding") == 0)
		{
			standing = 5;
		}
		file.ignore(100, '\n'); //Remove '\n'
		tryadd = studenttree->add(pname, gnumber, sname, standing);
		file.get(temppname, 100, ';'); //Start the next line reading
	}
	file.close();
	return tryadd;
}
