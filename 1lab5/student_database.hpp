#ifndef STUDENT_DATABASE_HPP
#define STUDENT_DATABASE_HPP

#include "student.hpp"

struct StudentNode
{
    STUDENT data;
    StudentNode* next;
    StudentNode* prev;

    StudentNode(STUDENT student_data);
};

class StudentDatabase
{
private:
    StudentNode* head;
    StudentNode* tail;
    int size;

    void copyString(char* dest, const char* src);
    bool stringsEqual(const char* str1, const char* str2);
    int stringLength(const char* str);
    void intToString(int num, char* str);
    int stringToInt(const char* str);


    void addStudentNode(STUDENT student);
    void removeStudentNode(StudentNode* node);

public:
    StudentDatabase();
    ~StudentDatabase();

    bool loadFromFile(const char* filename);
    bool saveToFile(const char* filename);

    void addStudent(STUDENT student);
    void addStudent(const char* name, int group, int age, int course);
    bool removeStudent(const char* name);


    void displayAll();


    void findStudentsByGroup(int group);
    void findStudentsByAge(int age);
    void findStudentsByCourse(int course);

   
    int getCount();
    bool isEmpty();
};

#endif