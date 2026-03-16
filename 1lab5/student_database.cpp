#include <iostream>
#include <fstream>
#include "student_database.hpp"



void StudentDatabase::copyString(char* dest, const char* src)
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

bool StudentDatabase::stringsEqual(const char* str1, const char* str2)
{
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0')
    {
        if (str1[i] != str2[i])
            return false;
        i++;
    }
    return (str1[i] == '\0' && str2[i] == '\0');
}

int StudentDatabase::stringLength(const char* str)
{
    int len = 0;
    while (str[len] != '\0')
    {
        len++;
    }
    return len;
}

void StudentDatabase::intToString(int num, char* str)
{
    if (num == 0)
    {
        str[0] = '0';
        str[1] = '\0';
        return;
    }

    int temp = num;
    int digits = 0;
    while (temp > 0)
    {
        temp = temp / 10;
        digits++;
    }

    int i = digits;
    str[i] = '\0';

    temp = num;
    while (temp > 0)
    {
        i--;
        str[i] = '0' + (temp % 10);
        temp = temp / 10;
    }
}

int StudentDatabase::stringToInt(const char* str)
{
    int result = 0;
    int i = 0;

    while (str[i] != '\0')
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            result = result * 10 + (str[i] - '0');
        }
        i++;
    }
    return result;
}



STUDENT::STUDENT()
{
    full_name[0] = '\0';
    group_number = 0;
    age = 0;
    course = 0;
}

STUDENT::STUDENT(const char* name, int group, int age_, int course_)
{
    int i = 0;
    while (name[i] != '\0' && i < 99)
    {
        full_name[i] = name[i];
        i++;
    }
    full_name[i] = '\0';

    group_number = group;
    age = age_;
    course = course_;
}

StudentNode::StudentNode(STUDENT student_data)
{
    int i = 0;
    while (student_data.full_name[i] != '\0' && i < 99)
    {
        data.full_name[i] = student_data.full_name[i];
        i++;
    }
    data.full_name[i] = '\0';

    data.group_number = student_data.group_number;
    data.age = student_data.age;
    data.course = student_data.course;

    next = nullptr;
    prev = nullptr;
}



StudentDatabase::StudentDatabase()
{
    head = nullptr;
    tail = nullptr;
    size = 0;
}

StudentDatabase::~StudentDatabase()
{
    StudentNode* current = head;
    while (current != nullptr)
    {
        StudentNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

void StudentDatabase::addStudentNode(STUDENT student)
{
    StudentNode* newNode = new StudentNode(student);

    if (head == nullptr)
    {
        head = tail = newNode;
    }
    else
    {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
}

void StudentDatabase::removeStudentNode(StudentNode* node)
{
    if (node == nullptr) return;

    if (node->prev != nullptr)
        node->prev->next = node->next;
    else
        head = node->next;

    if (node->next != nullptr)
        node->next->prev = node->prev;
    else
        tail = node->prev;

    delete node;
    size--;
}

bool StudentDatabase::loadFromFile(const char* filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Error: cannot open file " << filename << std::endl;
        return false;
    }

    this->~StudentDatabase();
    head = tail = nullptr;
    size = 0;

    const int BUFFER_SIZE = 256;
    char buffer[BUFFER_SIZE];

    while (file.getline(buffer, BUFFER_SIZE))
    {
        char name[100];
        char group_str[20];
        char age_str[20];
        char course_str[20];

        int buffer_index = 0;
        int field = 0;
        int field_index = 0;

        while (buffer[buffer_index] != '\0')
        {
            if (buffer[buffer_index] == ';')
            {
                if (field == 0)
                    name[field_index] = '\0';
                else if (field == 1)
                    group_str[field_index] = '\0';
                else if (field == 2)
                    age_str[field_index] = '\0';

                field++;
                field_index = 0;
            }
            else
            {
                if (field == 0)
                {
                    if (field_index < 99)
                        name[field_index++] = buffer[buffer_index];
                }
                else if (field == 1)
                {
                    if (field_index < 19)
                        group_str[field_index++] = buffer[buffer_index];
                }
                else if (field == 2)
                {
                    if (field_index < 19)
                        age_str[field_index++] = buffer[buffer_index];
                }
                else if (field == 3)
                {
                    if (field_index < 19)
                        course_str[field_index++] = buffer[buffer_index];
                }
            }
            buffer_index++;
        }

        if (field == 3)
            course_str[field_index] = '\0';

        int group = stringToInt(group_str);
        int age = stringToInt(age_str);
        int course = stringToInt(course_str);

        addStudent(name, group, age, course);
    }

    file.close();
    std::cout << "Loaded " << size << " students from file " << filename << std::endl;
    return true;
}

bool StudentDatabase::saveToFile(const char* filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Error: cannot create file " << filename << std::endl;
        return false;
    }

    StudentNode* current = head;
    while (current != nullptr)
    {
        int i = 0;
        while (current->data.full_name[i] != '\0')
        {
            file << current->data.full_name[i];
            i++;
        }

        file << ';' << current->data.group_number
            << ';' << current->data.age
            << ';' << current->data.course << std::endl;

        current = current->next;
    }

    file.close();
    std::cout << "Saved " << size << " students to file " << filename << std::endl;
    return true;
}

void StudentDatabase::addStudent(STUDENT student)
{
    addStudentNode(student);
}

void StudentDatabase::addStudent(const char* name, int group, int age, int course)
{
    STUDENT newStudent;

    int i = 0;
    while (name[i] != '\0' && i < 99)
    {
        newStudent.full_name[i] = name[i];
        i++;
    }
    newStudent.full_name[i] = '\0';

    newStudent.group_number = group;
    newStudent.age = age;
    newStudent.course = course;

    addStudentNode(newStudent);
}

bool StudentDatabase::removeStudent(const char* name)
{
    StudentNode* current = head;
    while (current != nullptr)
    {
        if (stringsEqual(current->data.full_name, name))
        {
            removeStudentNode(current);
            std::cout << "Student " << name << " removed." << std::endl;
            return true;
        }
        current = current->next;
    }

    std::cout << "Student " << name << " not found." << std::endl;
    return false;
}

void StudentDatabase::displayAll()
{
    if (isEmpty())
    {
        std::cout << "Database is empty." << std::endl;
        return;
    }

    std::cout << "=== List of all students ===" << std::endl;
    std::cout << "Total: " << size << " students" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Name\t\t\tGroup\tAge\tCourse" << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    StudentNode* current = head;
    int counter = 1;
    while (current != nullptr)
    {
        std::cout <<  ". ";
        std::cout << current->data.full_name;

      
        int name_length = stringLength(current->data.full_name);
        int spaces = 30 - name_length;
        for (int i = 0; i < spaces; i++)
            std::cout << ' ';

        std::cout << current->data.group_number << "    "
            << current->data.age << "    "
            << current->data.course << std::endl;

        current = current->next;
        counter++;
    }
}


void StudentDatabase::findStudentsByGroup(int group)
{
    std::cout << "=== Students of group " << group << " ===" << std::endl;

    StudentNode* current = head;
    bool found = false;
    while (current != nullptr)
    {
        if (current->data.group_number == group)
        {
            int i = 0;
            while (current->data.full_name[i] != '\0')
            {
                std::cout << current->data.full_name[i];
                i++;
            }

            std::cout << "\t" << current->data.age << " years\t"
                << current->data.course << " course" << std::endl;
            found = true;
        }
        current = current->next;
    }

    if (!found)
        std::cout << "No students in group " << group << " found." << std::endl;
}

void StudentDatabase::findStudentsByAge(int age)
{
    std::cout << "=== Students age " << age << " ===" << std::endl;

    StudentNode* current = head;
    bool found = false;
    while (current != nullptr)
    {
        if (current->data.age == age)
        {
            int i = 0;
            while (current->data.full_name[i] != '\0')
            {
                std::cout << current->data.full_name[i];
                i++;
            }

            std::cout << "\t" << current->data.group_number << " group\t"
                << current->data.course << " course" << std::endl;
            found = true;
        }
        current = current->next;
    }

    if (!found)
        std::cout << "No students age " << age << " found." << std::endl;
}

void StudentDatabase::findStudentsByCourse(int course)
{
    std::cout << "=== Students of course " << course << " ===" << std::endl;

    StudentNode* current = head;
    bool found = false;
    while (current != nullptr)
    {
        if (current->data.course == course)
        {
            int i = 0;
            while (current->data.full_name[i] != '\0')
            {
                std::cout << current->data.full_name[i];
                i++;
            }

            std::cout << "\t" << current->data.group_number << " group\t"
                << current->data.age << " years" << std::endl;
            found = true;
        }
        current = current->next;
    }

    if (!found)
        std::cout << "No students of course " << course << " found." << std::endl;
}

int StudentDatabase::getCount()
{
    return size;
}

bool StudentDatabase::isEmpty()
{
    return size == 0;
}