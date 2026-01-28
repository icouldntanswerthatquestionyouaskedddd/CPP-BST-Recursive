/**Program #: Project 4
 * Creator: Novia Weng
 * Due Date: 11.24.2025
 * Class: CS260
 * Purpose: This program is an implementation of a binary search tree, with recursive implementations of all operations on the tree. The binary search tree keeps track of student information which includes their program of study, name, unique 8-digit G#, and academic standing (5 levels ranging from Unacceptable to Outstanding). Users and display a list of all students sorted by G#, retrieve the information about any student with a given G#, add a student, remove a particular student based on G#, remove all students in a particular program, and monitor the performance of the tree by viewing the tree height and the number of items in the tree. At the start of the program, test data stored in a file called "students.txt" is loaded into the program, with all students in the file added to the tree. At the end of the program, the final sorted list of students is written to a file called "studenttreeoutput.txt" which is created if it does not already exist. This program utilizes different traversal styles to perform operations (i.e. inorder, preorder, postorder).
 *
 * This is the StudentTree.cpp module. It contains the function implementations for all the public and private member functions of the StudentTree class, which implements the BST and its operations. It also contains the constructor and destructor implementations.
 * **/


#include <cstring>
#include <fstream>
#include <iostream>
#include <algorithm>
#include "StudentTree.h"
#include "Student.h"

using namespace std;

StudentTree::StudentTree() //Constructor that initializes data members
{
	root = nullptr;
	size = 0;
}

StudentTree::~StudentTree() //Destructor that calls private recursive helper function, the destroy function below
{
	bool trydel = destroy(root);
}

bool StudentTree::destroy(Node * & root) //Private recursive helper function that destroys the tree. It takes the root of the tree (or subtree) as an argument passed by reference to directly edit the value stored in the pointer. Postorder traversal is used for the deletion. Returns true when completed. 
{
	if (root)
	{
		destroy(root->leftChild);
		destroy(root->rightChild);
		delete root;
		root = nullptr;
	}
	return true;
}

bool StudentTree::add(char * pname, int gnum, char * sname, int standing) //Public add function that creates a new Student, sets its data fields to the arguments which are program name pname, G# gnum, student name sname, and academic standing standing, then calls the private recursive helper function addR to recursively add the new Student. Returns the value of addR.
{
	Student * newstudent = new Student();
	bool trypname = newstudent->setpname(pname);
	bool trygnum = newstudent->setgnumber(gnum);
	bool trysname = newstudent->setsname(sname);
	bool trystanding = newstudent->setstanding(standing);
	return addR(root, newstudent);
}

bool StudentTree::addR(Node * & root, Student * newstudent) //Private recursive helper function that recursively adds the new Student given by the newstudent pointer argument by finding the correct node pointer to edit, passing the pointer root by reference so it can be edited directly. The correct pointer is found efficiently by comparison of the value of the new Student's G# to the current root's G#. To add the new Student, a new node pointing to the student is created. The function increments the size variable of the StudentTree and returns true when the new student is added.
{
	if (!root)
	{
		Node * newnode = new Node(newstudent);
		root = newnode;
		size++;
		return true;
	}
	else if (newstudent->getgnum() < root->data->getgnum())
	{
		return addR(root->leftChild, newstudent);
	}
	else if (newstudent->getgnum() > root->data->getgnum())
	{
		return addR(root->rightChild, newstudent);
	}
}

bool StudentTree::display() //Calls the private recursive helper function displayR to print the students listed in order of G#. Returns the value of displayR.
{
	/**FOR TESTING:
	bool trytreeprint = treedisplay(root, 0);
	**/
	return displayR(root);
}

bool StudentTree::displayR(Node * root) //Private recursive helper function that uses inorder traversal to print the students in the tree listed in order of G#. The argument pointer points to the root of the tree (or subtree). Returns true when completed.
{
	if (!root)
	{
		return true;
	}
	else
	{
		bool tryleft = displayR(root->leftChild);
		bool tryroot = root->data->display();
		bool tryright = displayR(root->rightChild);
		return true;
	}
}

bool StudentTree::gremove(int gnumber) //Calls the private recursive helper function to remove a single Student from the tree based on G# given by the argument gnumber. Retuns the value of gremoveR.
{
	return gremoveR(gnumber, root);
}

bool StudentTree::gremoveR(int gnumber, Node * & root) //Private recursive helper function that recursively locates the pointer to the node of a Student in the tree with a G# matching the one given by the argument gnumber, passing the root pointer argument by reference to edit it directly. The function passes the root pointer into the helper function remove, and returns true if a student with the given G# is found (false if not). The function uses comparison of the G# value to the current root's Student's G# value to quickly locate the target node.
{
	bool found = false;
	if (!root)
	{
		return false;
	}
	else if (root->data->getgnum() == gnumber)
	{
		found = remove(root);
		return found;
	}
	else if (gnumber > root->data->getgnum())
	{
		return gremoveR(gnumber, root->rightChild);
	}
	else if (gnumber < root->data->getgnum())
	{
		return gremoveR(gnumber, root->leftChild);
	}
}

bool StudentTree::remove(Node * & root) //Private helper function that removes the node at given root pointer, passed in by reference as an argument. The function takes care of all cases, calling the private recursive helper function delsuccessor. When the node is removed, the size variable is decremented, and the function returns true if the removal is finished and false if the given root pointer was null. 
{
	if (!root)
	{
		return false;
	}
	if (!root->leftChild && !root->rightChild)
	{
		delete root;
		root = nullptr;
	}
	else if (root->leftChild && root->rightChild)
	{
		Student * successordata = delsuccessor(root->rightChild); //Determines the successor node's stored student and deletes the successor node by calling delsuccessor with the right child of the root passed in (this node will be the successor if it has no left child).
		delete root->data;
		root->data = successordata;
	}
	else if (root->leftChild)
	{
		Node * oldroot = root;
		root = oldroot->leftChild;
		oldroot->leftChild = nullptr;
		delete oldroot;
	}
	else if (root->rightChild)
	{
		Node * oldroot = root;
		root = oldroot->rightChild;
		oldroot->rightChild = nullptr;
		delete oldroot;
	}
	size--;
	return true;
}

Student * StudentTree::delsuccessor(Node * & root) //Private recursive helper function that deletes the successor to a node. It removes the successor node without removing its data, returning the data item to be used by the remove function. The argument root is meant to pass in the right child of the node whose successor is being operated on (as this is the successor if it has no left child), and it is passed by reference to be edited directly and replaced with its right child.
{
	if (!root->leftChild) //root is successor
	{
		Student * successordata = root->data;
		root->data = nullptr;
		Node * successorrightchild = root->rightChild;
		delete root;
		root = successorrightchild;
		return successordata;
	}
	else
	{
		return delsuccessor(root->leftChild);
	}
}

bool StudentTree::premove(char * program) //Calls the private recursive helper function premoveR to remove all Students in the tree for a program given by the program argument. The function stores a boolean value for whether students have been found for the given program and returns this value when all has been evaluated.
{
	bool found = false;
	bool trypremove = premoveR(program, root, found);
	return found;
}

bool StudentTree::premoveR(char * program, Node * & root, bool & found) //Private recursive helper function that deletes the nodes for all students of a particular program, given by the program argument. The variable found is passed in from the premove function to determine if any students for the given program are found. Uses postorder traversal and calls the remove function when a match is located, passing in the current root, which is passed in by reference as an argument to this function. Returns the value of found when completed.
{
	if (!root)
	{
		return false;
	}
	else
	{
		bool tryleft = premoveR(program, root->leftChild, found);
		bool tryright = premoveR(program, root->rightChild, found);
		if (strcmp(root->data->getpname(), program) == 0)
		{
			found = remove(root);
		}
	}
	return found;
}

bool StudentTree::retrieve(int gnumber, Student * foundstudent[]) //Calls the private recursive helper function retrieveR to fill the given Student pointer array, the founstudent array argument, with the pointer to the Student with a G# matching that given by the argument gnumber. Returns true if a Student was located and false if not.
{
	foundstudent[0] = retrieveR(gnumber, root);
	if (foundstudent[0] != nullptr)
	{
		return true;
	}
	return false;
}

Student * StudentTree::retrieveR(int gnumber, Node * root) //Private recursive helper function that speedily locates the Student with a G# matching that given by the gnumber argument through comparisons with the gnumber of the Student stored in the current root (passed as a pointer argument into this function). Once located, the function returns the Student pointer found, or returns null if no node containing such a Student is found.
{
	if (!root)
	{
		return nullptr;
	}
	else if (root->data->getgnum() == gnumber)
	{
		return root->data;
	}
	else if (gnumber > root->data->getgnum())
	{
		return retrieveR(gnumber, root->rightChild);
	}
	else if (gnumber < root->data->getgnum())
	{
		return retrieveR(gnumber, root->leftChild);
	}
}

bool StudentTree::monitor() //This function prints both the height and the size of the tree. The size uses the size variable of the StudentTree class, which is updated each time a new node is added or removed. The height uses the height of the tree calculated by the private recursive helper function getheight. Returns true when completed.
{
	int height = getheight(root);	
	cout << "TREE HEIGHT: " << height << endl;
	cout << "TOTAL STUDENTS IN TREE: " << size << endl;
	return true;
}

int StudentTree::getheight(Node * root) const //Private recursive helper function that calculates and returns the height of the tree as a constant. The pointer root passes in the root of the tree (or subtree).
{
	if (!root)
	{
		return 0;
	}
	else
	{
		return 1 + max(getheight(root->leftChild), getheight(root->rightChild));
	}	

}

bool StudentTree::writefile() //Opens file input to a file called "studenttreeoutput.txt", creating it if it does not already exist. Calls the private recursive helper function writefileR to write the Students in a list to the file and returns its value.
{
	bool trywrite;
	ofstream file("studenttreeoutput.txt");
	if (file.is_open())
	{
		trywrite = writefileR(root, file);
	}
	file.close();
	return trywrite;
}

bool StudentTree::writefileR(Node * root, ofstream & file) //Private recursive helper function that writes the Students in the tree in a list sorted by G# into the file passed in by reference as the file argument. The root pointer argument keeps track of the root of the tree (or subtree). The function uses inorder traversal to write the list in sorted order, calling the Student object's writefile function to print that Student's information for each individual Student. Returns true when completed.
{
	if (!root)
	{
		return true;
	}
	else
	{
		bool tryleft = writefileR(root->leftChild, file);
		bool tryroot = root->data->writefile(file);
		bool tryright = writefileR(root->rightChild, file);
		return true;
	}
}



/*********FOR TESTING: OTHER FORMULA FOR PREMOVE********
bool StudentTree::premoveR(char * program, Node * & root, bool & found)
{
	if (!root)
	{
		return found;
	}
	else if (strcmp(root->data->getpname(), program) == 0)
	{
		found = remove(root);
		bool tryroot = premoveR(program, root, found);
	}
	else if (root)
	{
		bool tryleft = premoveR(program, root->leftChild, found);
		bool tryright = premoveR(program, root->rightChild, found);
	}
	return found;
}**/


/**FOR TESTING: TREE-STYLE VISUAL DISPLAY OF ALL G#s IN BST
bool StudentTree::treedisplay(Node * root, int levelscount)
{
	if (root && root->rightChild)
	{
		treedisplay(root->rightChild, levelscount + 1);
	}
	for (int tab = 0; tab < levelscount; tab++)
	{
		cout << "\t";
	}
	if (root)
	{
		cout << root->data->getgnum() << endl;
	}
	else
	{
		cout << endl;
	}
	if (root && root->leftChild)
	{
		treedisplay(root->leftChild, levelscount + 1);
	}
}

**/
