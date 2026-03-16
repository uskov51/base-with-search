#ifndef STUDENT_HPP
#define STUDENT_HPP

struct STUDENT
{
    char full_name[100];  // ФИО (максимум 99 символов + '\0')
    int group_number;     // Номер группы
    int age;              // Возраст
    int course;           // Курс

   
    STUDENT();

   
    STUDENT(const char* name, int group, int age_, int course_);
};

#endif