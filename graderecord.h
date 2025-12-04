#ifndef GRADERECORD_H
#define GRADERECORD_H

#include <QString>

struct GradeRecord
{
    int     id = -1;
    QString student;
    QString subject;
    QString teacher;
    int     grade;
};

#endif // GRADERECORD_H
