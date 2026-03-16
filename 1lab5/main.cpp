#include <iostream>
#include "student_database.hpp"

int main()
{
    std::cout << "=== STUDENT DATABASE TEST ===" << std::endl;

    StudentDatabase db;
    db.loadFromFile("students.txt");
    std::cout << "\n1. Adding students:" << std::endl;
    
    db.displayAll();

    std::cout << "\n2. Search students of group 101:" << std::endl;
    db.findStudentsByGroup(101);

    std::cout << "\n3. Search students age 20:" << std::endl;
    db.findStudentsByAge(20);

    std::cout << "\n4. Search students of course 1:" << std::endl;
    db.findStudentsByCourse(1);

    std::cout << "\n5. Remove student Petrov Petr:" << std::endl;
    db.removeStudent("Petrov Petr");

    std::cout << "\n6. Database after removal:" << std::endl;
    db.displayAll();

    std::cout << "\n7. Saving to file..." << std::endl;
    db.saveToFile("students.txt");

    std::cout << "\n8. Creating new database and loading from file..." << std::endl;
    StudentDatabase db2;
    db2.loadFromFile("students.txt");

    std::cout << "\n9. Loaded database content:" << std::endl;
    db2.displayAll();

    return 0;
}