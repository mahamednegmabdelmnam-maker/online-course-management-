Online Course Management System

A menu-driven C++ console application for managing courses and student enrollments.
Built as the final lab project for the Data Structure (Level 2) course.

The data is stored in memory using two singly linked lists implemented by hand
(no std::list or std::vector):

• a list of courses
• a list of enrollment records

Features

Courses

• Add a course
• Display all courses
• Search a course by ID
• Update course information
• Delete a course (only if it has no enrollments)

Enrollments

• Enroll a student in an existing course
• Display all enrollments
• Search by enrollment ID or by student number
• Update enrollment information
• Delete an enrollment

Bonus

• Display the students enrolled in a selected course
• Sort enrollments by student name (bubble sort on the linked list)

Data fields

Record
Fields
Course
Course ID, Course Name, Instructor Name, Credit Hours
Enrollment
Enrollment ID, Student Name, Student Number, Course ID, Enroll Date

Each enrollment stores the Course ID of the course it belongs to. A course that still
has enrollments cannot be deleted, so enrollments never point to a missing course.

Build and run

Requires a C++ compiler such as g++ (C++11 or newer).

g++ -std=c++11 -Wall -o cms main.cpp
./cms          # on Windows: cms.exe

How it works

head -> [Course 101] -> [Course 102] -> NULL        (coursesHead)

head -> [Enrollment 1] -> [Enrollment 2] -> NULL    (enrollHead)
         courseId = 101    courseId = 102

Every operation walks the list with a cur pointer (cur = cur->next). Deleting a node
uses a prev pointer so the previous node can skip over the deleted one.

Project structure

.
├── main.cpp      # the whole program
├── README.md
└── .gitignore

Team

• Add team member names here
