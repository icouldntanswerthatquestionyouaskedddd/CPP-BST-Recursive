/**Program #: Project 4
 * Creator: Novia Weng
 * Due Date: 11.24.2025
 * Class: CS260
 * Purpose: This program is an implementation of a binary search tree, with recursive implementations of all operations on the tree. The binary search tree keeps track of student information which includes their program of study, name, unique 8-digit G#, and academic standing (5 levels ranging from Unacceptable to Outstanding). Users and display a list of all students sorted by G#, retrieve the information about any student with a given G#, add a student, remove a particular student based on G#, remove all students in a particular program, and monitor the performance of the tree by viewing the tree height and the number of items in the tree. At the start of the program, test data stored in a file called "students.txt" is loaded into the program, with all students in the file added to the tree. At the end of the program, the final sorted list of students is written to a file called "studenttreeoutput.txt" which is created if it does not already exist. This program utilizes different traversal styles to perform operations (i.e. inorder, preorder, postorder).
 *
 * This is the StudentTree.h module. It contains the function declarations for all the public and private member functions of the StudentTree class, which implements the BST and its operations. It also contains instantiations for all private data members, including the root pointer and the size variable for keeping track of the size of the tree. The private Node struct and its constructor and destructor are also defined here, including its private data members (the data pointer and left and right child pointers for each node). The Node struct is used to represent the nodes of the binary search tree implementation.
 * **/


#ifndef _STUDENT_TREE_
#define _STUDENT_TREE_

#include <cstring>
#include <fstream>
#include "Student.h"

class StudentTree
{
	public:
		StudentTree();
		~StudentTree();
		bool add(char * pname, int gnum, char * sname, int standing);
		bool display();
		bool gremove(int gnumber);
		bool premove(char * program);
		bool retrieve(int gnumber, Student * foundstudent[]);
		bool monitor();
		bool writefile();

	private:
		struct Node //Nodes of the tree
		{
			Node(Student * student) //Constructor that takes a Student pointer as its argument to construct a Node pointing to that student
			{
				data = student;
				leftChild = nullptr;
				rightChild = nullptr;
			};
			~Node() //Destructor that deletes the Student by calling the Student object's destructor and returns pointers to null
			{
				delete data;
				data = nullptr;
				leftChild = nullptr;
				rightChild = nullptr;
			}
			Student * data;
			Node * leftChild;
			Node * rightChild;
		};
		Node * root; //Pointer to the root of the tree
		int size; //Number of items in the tree

		bool destroy(Node * & current);
		bool addR(Node * & current, Student * newstudent);
		bool displayR(Node * root);
		bool gremoveR(int gnumber, Node * & root);
		bool remove(Node * & root);
		Student * delsuccessor(Node * & root);
		bool premoveR(char * program, Node * & root, bool & found);
		Student * retrieveR(int gnumber, Node * root);
		int getheight(Node * root) const;
		bool writefileR(Node * root, std::ofstream & file);

		/**FOR TESTING: Function for printing out a tree-style visual representation of the BST
		bool treedisplay(Node * root, int levelscount);
		**/
};

#endif // _STUDENT_TREE_
