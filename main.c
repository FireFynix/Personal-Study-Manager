#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>

#define MAX_SUBJECTS 10
#define MIN_SUBJECTS 1
#define MAX_STUDY_DAYS 3
#define MIN_STUDY_DAYS 1
#define MAX_TESTS 10
#define MIN_TESTS 1

#define CLASS_CODE_SIZE 20
#define MAX_CLASS_CODE_LEN 19
#define SUBJECT_NAME_SIZE 100
#define MAX_SUBJECT_NAME_LEN 99
#define INPUT_BUFFER_SIZE 256

#define LETTER_GRADE_SIZE 3
#define TEACHER_NAME_SIZE 51
#define MAX_TEACHER_NAME_LEN 50
#define TEACHER_PHONE_SIZE 11
#define TEACHER_PHONE_LEN 10
#define TEACHER_EMAIL_SIZE 101
#define MAX_TEACHER_EMAIL_LEN 100

#define MIN_STRING_LEN 1
#define REQUIRED_AT_COUNT 1
#define INDEX_NOT_FOUND (-1)

#define READ_LINE_OK 0
#define READ_LINE_OVERFLOW 1
#define READ_LINE_EOF 2

#define MIN_GRADE_A_PLUS 9.0f
#define MIN_GRADE_A 8.5f
#define MIN_GRADE_B_PLUS 8.0f
#define MIN_GRADE_B 7.0f
#define MIN_GRADE_C_PLUS 6.5f
#define MIN_GRADE_C 5.5f
#define MIN_GRADE_D_PLUS 5.0f
#define MIN_GRADE_D 4.0f

#define GPA4_A_PLUS 4.0f
#define GPA4_A 4.0f
#define GPA4_B_PLUS 3.5f
#define GPA4_B 3.0f
#define GPA4_C_PLUS 2.5f
#define GPA4_C 2.0f
#define GPA4_D_PLUS 1.5f
#define GPA4_D 1.0f
#define GPA4_F 0.0f
#define GPA4_INVALID (-1.0f)

#define MIN_CREDITS 0
#define MAX_CREDITS 20
#define MIN_SEMESTER 1
#define MAX_SEMESTER INT_MAX
#define MIN_SESSIONS 0
#define MAX_SESSIONS 30
#define MIN_GRADE 0.0f
#define MAX_GRADE 10.0f
#define ZERO_ABSENT_RATE 0.0f

#define MIN_HOUR 0
#define MAX_HOUR 23
#define MIN_MINUTE 0
#define MAX_MINUTE 59
#define MINUTES_PER_HOUR 60

#define MIN_WEEKDAY 2
#define MAX_WEEKDAY 8
#define WEEKDAY_COUNT 7
#define WEEKDAY_NAME_SIZE 10

#define MIN_YEAR 2026
#define MAX_YEAR 2032
#define MIN_MONTH 1
#define MAX_MONTH 12
#define MIN_DAY 1
#define MAX_DAY_SHORT_MONTH 30
#define MAX_DAY_LONG_MONTH 31
#define MAX_DAY_FEB_LEAP 29
#define MAX_DAY_FEB_NORMAL 28
#define MONTH_FEB 2
#define MONTH_APR 4
#define MONTH_JUN 6
#define MONTH_SEP 9
#define MONTH_NOV 11
#define LEAP_DIV_4 4
#define LEAP_DIV_100 100
#define LEAP_DIV_400 400

#define GRADE_SCALE 10.0f
#define ROUND_HALF_OFFSET 0.5f
#define ROUND_DOUBLE_FACTOR 2
#define PERCENT_SCALE 100.0f
#define COMMON_TEST_MULTIPLE 2520
#define GPA_SCALE_DIVISOR 10
#define GPA_DECIMAL_BASE 100

#define PROMPT_CREDITS 1
#define PROMPT_SEMESTER 2
#define PROMPT_STUDY_DAYS 3
#define PROMPT_WEEKDAY_DAY1 4
#define PROMPT_WEEKDAY_DAY2 5
#define PROMPT_WEEKDAY_DAY3 6
#define PROMPT_TOTAL_SESSIONS 7
#define PROMPT_ABSENT_SESSIONS 8
#define PROMPT_NUM_TESTS 9
#define PROMPT_NUM_SUBJECTS 10
#define PROMPT_SEARCH_SEMESTER 11
#define PROMPT_EDIT_CHOICE 12

#define PROMPT_BEGIN_DATE 1
#define PROMPT_END_DATE 2
#define PROMPT_CURRENT_DATE 3
#define PROMPT_CLASS_CODE 1
#define PROMPT_SUBJECT_NAME 2
#define DAY_INDEX_FIRST 1
#define DAY_INDEX_SECOND 2

#define EDIT_CHOICE_BASIC 1
#define EDIT_CHOICE_SCHEDULE 2
#define EDIT_CHOICE_PERIOD 3
#define EDIT_CHOICE_TEACHER 4
#define EDIT_CHOICE_ATTENDANCE 5
#define EDIT_CHOICE_GRADE_INFO 6
#define EDIT_CHOICE_ALL 7

typedef struct
{
    int day;
    int month;
    int year;
} Date;

typedef struct
{
    int weekday;
    int startHour;
    int startMinute;
    int endHour;
    int endMinute;
} Session;

typedef struct
{
    char name[TEACHER_NAME_SIZE];
    char phone[TEACHER_PHONE_SIZE];
    char email[TEACHER_EMAIL_SIZE];
} Teacher;

typedef struct
{
    int totalSessions;
    int absentSessions;
} Attendance;

typedef struct
{
    int numSessions;
    Session sessions[MAX_STUDY_DAYS];
} Schedule;

typedef struct
{
    Date beginDate;
    Date endDate;
} Period;

typedef struct
{
    int numTests;
    float grades[MAX_TESTS];
    float finalSum;
    char letterGrade[LETTER_GRADE_SIZE];
} GradeInfo;

typedef struct
{
    char classCode[CLASS_CODE_SIZE];
    char subjectName[SUBJECT_NAME_SIZE];
    int credits;
    int semester;
    Schedule schedule;
    Period period;
    Teacher teacher;
    Attendance attendance;
    GradeInfo gradeInfo;
} Subject;

typedef struct
{
    Subject subjects[MAX_SUBJECTS];
    int numSubjects;
} SubjectList;

float calculateSum(GradeInfo gradeInfo);
float calculateAvg(GradeInfo gradeInfo);
bool isTimeInvalid(Session session);
void printWeekday(int w);
bool isAttendanceInvalid(Attendance attendance);
float calculateAbsentRate(Attendance attendance);
int readValidInput(int min, int max, int promptId);
Attendance readAttendance(void);
void printAttendanceInfo(Attendance attendance);

Session readExactSchedule(int dayIndex);
void printSession(Session session);
Schedule readSchedule(void);
void printSchedule(Schedule schedule);
bool isDateInvalid(Date date);
bool isPeriodInvalid(Period period);
Date readExactDate(int promptId);
Period readPeriod(void);
void printExactDate(Date date);
void printPeriod(Period period);

GradeInfo syncGradeSummary(GradeInfo gradeInfo);
bool isGradeInfoValid(GradeInfo gradeInfo);
GradeInfo readGradeInfo(void);
void printGrades(GradeInfo gradeInfo);
void printGradeInfo(GradeInfo gradeInfo);

void clearInputBuffer(void);
void trimWhitespace(char str[]);
bool hasWhitespace(char str[]);

void readValidString(char dest[], int maxLen, bool allowInternalSpaces, int promptId);
void assignLetterGrade(char letterGrade[], float avg);
float convertLetterToGpa4(const char letterGrade[]);
void printGradebook(SubjectList subjectList);
void printSemesterGpa(SubjectList subjectList, int searchS);
int readTrimmedLine(char buffer[], int bufferSize);
bool isValidPhoneNumber(const char phone[]);
bool isValidEmail(const char email[]);
void readTeacherName(char dest[]);
void readTeacherPhone(char dest[]);
void readTeacherEmail(char dest[]);
Teacher readTeacher(void);
void printTeacherInfo(Teacher teacher);
void printClassCodeList(SubjectList subjectList);
void readSearchClassCode(char dest[]);
Subject readSubject(void);
SubjectList readSubjectList(void);
void printSubjectInfo(Subject subject, int subjectIndex);
void searchSubjectByClassCode(SubjectList subjectList, const char searchCode[]);
void printAllSubjects(SubjectList subjectList);
void printSubjectsBySemester(SubjectList subjectList, int searchSemester);
bool isDateBefore(Date firstDate, Date secondDate);
int findSubjectIndexByClassCode(SubjectList subjectList, const char targetClassCode[]);
SubjectList addSubject(SubjectList subjectList);
Subject editSubjectSection(Subject subject, int editChoice);
SubjectList editSubject(SubjectList subjectList);
SubjectList deleteSubject(SubjectList subjectList);

int main(void)
{
    SubjectList subjectList = readSubjectList();

    clearInputBuffer();

    subjectList = addSubject(subjectList);
    subjectList = editSubject(subjectList);
    subjectList = deleteSubject(subjectList);

    printAllSubjects(subjectList);

    printf("\n");
    int searchSemester = readValidInput(MIN_SEMESTER, MAX_SEMESTER, PROMPT_SEARCH_SEMESTER);

    printSubjectsBySemester(subjectList, searchSemester);
    printSemesterGpa(subjectList, searchSemester);

    printGradebook(subjectList);

    printClassCodeList(subjectList);

    printf("\n");
    clearInputBuffer();
    char searchCode[CLASS_CODE_SIZE];
    readSearchClassCode(searchCode);
    searchSubjectByClassCode(subjectList, searchCode);

    return 0;
}

float calculateSum(GradeInfo gradeInfo)
{
    float sum = MIN_GRADE;
    for (int i = 0; i < gradeInfo.numTests; i++)
    {
        sum += gradeInfo.grades[i];
    }
    return sum;
}

float calculateAvg(GradeInfo gradeInfo)
{
    if (gradeInfo.numTests == 0)
    {
        return MIN_GRADE;
    }

    int sum10 = (int)(gradeInfo.finalSum * GRADE_SCALE + ROUND_HALF_OFFSET);
    int avg10 = (ROUND_DOUBLE_FACTOR * sum10 + gradeInfo.numTests) / (ROUND_DOUBLE_FACTOR * gradeInfo.numTests);
    return (float)avg10 / GRADE_SCALE;
}

bool isTimeInvalid(Session session)
{
    bool isStartHourValid   = session.startHour >= MIN_HOUR && session.startHour <= MAX_HOUR;
    bool isEndHourValid     = session.endHour >= MIN_HOUR && session.endHour <= MAX_HOUR;
    bool isStartMinuteValid = session.startMinute >= MIN_MINUTE && session.startMinute <= MAX_MINUTE;
    bool isEndMinuteValid   = session.endMinute >= MIN_MINUTE && session.endMinute <= MAX_MINUTE;
    bool isEndAfterStart    = (session.endHour * MINUTES_PER_HOUR + session.endMinute) > (session.startHour * MINUTES_PER_HOUR + session.startMinute);
    return !(isStartHourValid && isEndHourValid && isStartMinuteValid && isEndMinuteValid && isEndAfterStart);
}

void printWeekday(int w)
{
    const char weekdayNames[WEEKDAY_COUNT][WEEKDAY_NAME_SIZE] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday",
        "Sunday"
    };

    if (w >= MIN_WEEKDAY && w <= MAX_WEEKDAY)
    {
        printf("%s", weekdayNames[w - MIN_WEEKDAY]);
    }
}

bool isAttendanceInvalid(Attendance attendance)
{
    return !((attendance.totalSessions >= MIN_SESSIONS && attendance.totalSessions <= MAX_SESSIONS)
        && (attendance.absentSessions >= MIN_SESSIONS && attendance.absentSessions <= MAX_SESSIONS)
        && (attendance.totalSessions - attendance.absentSessions >= MIN_SESSIONS));
}

float calculateAbsentRate(Attendance attendance)
{
    if (attendance.totalSessions == MIN_SESSIONS)
    {
        return ZERO_ABSENT_RATE;
    }
    return ((float)attendance.absentSessions / (float)attendance.totalSessions) * PERCENT_SCALE;
}

int readValidInput(int min, int max, int promptId)
{
    long long val;
    bool isInvalid;
    do
    {
        switch (promptId)
        {
            case PROMPT_CREDITS:
                printf("Insert the number of credits: ");
                break;
            case PROMPT_SEMESTER:
                printf("Enter semester: ");
                break;
            case PROMPT_STUDY_DAYS:
                printf("Enter number of studying days per week (1-3): ");
                break;
            case PROMPT_WEEKDAY_DAY1:
                printf("Enter weekday for day 1: ");
                break;
            case PROMPT_WEEKDAY_DAY2:
                printf("Enter weekday for day 2: ");
                break;
            case PROMPT_WEEKDAY_DAY3:
                printf("Enter weekday for day 3: ");
                break;
            case PROMPT_TOTAL_SESSIONS:
                printf("Enter total sessions: ");
                break;
            case PROMPT_ABSENT_SESSIONS:
                printf("Enter absent sessions: ");
                break;
            case PROMPT_NUM_TESTS:
                printf("Enter number of tests: ");
                break;
            case PROMPT_NUM_SUBJECTS:
                printf("Enter number of subjects (1-10): ");
                break;
            case PROMPT_SEARCH_SEMESTER:
                printf("Enter semester to search: ");
                break;
            case PROMPT_EDIT_CHOICE:
                printf("Enter section to edit (1-Basic, 2-Schedule, 3-Period, 4-Teacher, 5-Attendance, 6-Grades, 7-All): ");
                break;
            default:
                break;
        }
        scanf("%lld", &val);
        isInvalid = !(val >= min && val <= max);

        if (isInvalid)
        {
            if (promptId == PROMPT_CREDITS)
            {
                printf("Credits only from 0 to 20, please retry\n");
            }
            else if (promptId == PROMPT_TOTAL_SESSIONS || promptId == PROMPT_ABSENT_SESSIONS)
            {
                printf("Error: Not valid, retry.\n");
            }
            else if (promptId == PROMPT_NUM_TESTS || promptId == PROMPT_NUM_SUBJECTS)
            {
                printf("Error: Entry must be between 1 and 10\n");
            }
            else
            {
                printf("Error: not valid, please retry.\n");
            }
        }
    } while (isInvalid);
    return (int)val;
}

Attendance readAttendance(void)
{
    Attendance attendance;
    bool isInvalid;
    do
    {
        attendance.totalSessions = readValidInput(MIN_SESSIONS, MAX_SESSIONS, PROMPT_TOTAL_SESSIONS);
        attendance.absentSessions = readValidInput(MIN_SESSIONS, MAX_SESSIONS, PROMPT_ABSENT_SESSIONS);

        isInvalid = isAttendanceInvalid(attendance);
        if (isInvalid)
        {
            printf("Error: Not valid, retry.\n");
        }
    } while (isInvalid);

    return attendance;
}

void printAttendanceInfo(Attendance attendance)
{
    float absentRate = calculateAbsentRate(attendance);
    printf("Total sessions: %d, Absent sessions: %d | Non - Attendance Rate: %.2f%%\n", attendance.totalSessions, attendance.absentSessions, absentRate);
}

Session readExactSchedule(int dayIndex)
{
    Session session;
    int promptId = (dayIndex == DAY_INDEX_FIRST) ? PROMPT_WEEKDAY_DAY1 : ((dayIndex == DAY_INDEX_SECOND) ? PROMPT_WEEKDAY_DAY2 : PROMPT_WEEKDAY_DAY3);
    session.weekday = readValidInput(MIN_WEEKDAY, MAX_WEEKDAY, promptId);

    bool isInvalidTime;

    do
    {
        printf("Enter start time (h1, m1) and end time (h2, m2): ");
        scanf("%d %d %d %d", &session.startHour, &session.startMinute, &session.endHour, &session.endMinute);
        isInvalidTime = isTimeInvalid(session);
        if (isInvalidTime)
        {
            printf("Error: not valid, please retry.\n");
        }
    } while (isInvalidTime);

    return session;
}

void printSession(Session session)
{
    printWeekday(session.weekday);
    printf(" %02d:%02d - %02d:%02d", session.startHour, session.startMinute, session.endHour, session.endMinute);
}

Schedule readSchedule(void)
{
    Schedule schedule;
    schedule.numSessions = readValidInput(MIN_STUDY_DAYS, MAX_STUDY_DAYS, PROMPT_STUDY_DAYS);
    for (int i = 0; i < schedule.numSessions; i++)
    {
        schedule.sessions[i] = readExactSchedule(i + 1);
    }
    return schedule;
}

void printSchedule(Schedule schedule)
{
    for (int i = 0; i < schedule.numSessions; i++)
    {
        printSession(schedule.sessions[i]);
        if (i < schedule.numSessions - 1)
        {
            printf(", ");
        }
    }
}

bool isDateInvalid(Date date)
{
    if (date.year < MIN_YEAR || date.year > MAX_YEAR || date.month < MIN_MONTH || date.month > MAX_MONTH || date.day < MIN_DAY)
    {
        return true;
    }
    if (date.month == MONTH_APR || date.month == MONTH_JUN || date.month == MONTH_SEP || date.month == MONTH_NOV)
    {
        return (date.day > MAX_DAY_SHORT_MONTH);
    }
    if (date.month == MONTH_FEB)
    {
        bool isLeap = (date.year % LEAP_DIV_4 == 0 && date.year % LEAP_DIV_100 != 0) || (date.year % LEAP_DIV_400 == 0);
        return (isLeap ? (date.day > MAX_DAY_FEB_LEAP) : (date.day > MAX_DAY_FEB_NORMAL));
    }
    return (date.day > MAX_DAY_LONG_MONTH);
}

bool isPeriodInvalid(Period period)
{
    if (period.endDate.year != period.beginDate.year)
    {
        return (period.endDate.year < period.beginDate.year);
    }
    if (period.endDate.month != period.beginDate.month)
    {
        return (period.endDate.month < period.beginDate.month);
    }
    return (period.endDate.day <= period.beginDate.day);
}

Date readExactDate(int promptId)
{
    Date date;
    bool isInvDate;

    do
    {
        if (promptId == PROMPT_BEGIN_DATE)
        {
            printf("Enter beginning date (DD MM YYYY): ");
        }
        else if (promptId == PROMPT_CURRENT_DATE)
        {
            printf("Enter current date (DD MM YYYY): ");
        }
        else
        {
            printf("Enter ending date (DD MM YYYY): ");
        }
        scanf("%d %d %d", &date.day, &date.month, &date.year);

        isInvDate = isDateInvalid(date);

        if (isInvDate)
        {
            printf("Error, not valid, please retry.\n");
        }
    } while (isInvDate);

    return date;
}

Period readPeriod(void)
{
    Period period;
    bool isPeriodInv;

    do
    {
        period.beginDate = readExactDate(PROMPT_BEGIN_DATE);
        period.endDate = readExactDate(PROMPT_END_DATE);

        isPeriodInv = isPeriodInvalid(period);
        if (isPeriodInv)
        {
            printf("Error, not valid, please retry.\n");
        }
    } while (isPeriodInv);

    return period;
}

void printPeriod(Period period)
{
    printf("Beginning time: ");
    printExactDate(period.beginDate);
    printf("Ending time: ");
    printExactDate(period.endDate);
}

GradeInfo syncGradeSummary(GradeInfo gradeInfo)
{
    gradeInfo.finalSum = calculateSum(gradeInfo);
    float avg = calculateAvg(gradeInfo);
    assignLetterGrade(gradeInfo.letterGrade, avg);
    return gradeInfo;
}

bool isGradeInfoValid(GradeInfo gradeInfo)
{
    if (gradeInfo.numTests < MIN_TESTS || gradeInfo.numTests > MAX_TESTS)
    {
        return false;
    }

    GradeInfo expected = syncGradeSummary(gradeInfo);
    int actualSum10 = (int)(gradeInfo.finalSum * GRADE_SCALE + ROUND_HALF_OFFSET);
    int expectedSum10 = (int)(expected.finalSum * GRADE_SCALE + ROUND_HALF_OFFSET);
    if (actualSum10 != expectedSum10)
    {
        return false;
    }

    return (strcmp(gradeInfo.letterGrade, expected.letterGrade) == 0);
}

GradeInfo readGradeInfo(void)
{
    GradeInfo gradeInfo;
    gradeInfo.numTests = readValidInput(MIN_TESTS, MAX_TESTS, PROMPT_NUM_TESTS);

    float g;
    bool isGInvalid;
    for (int i = 0; i < gradeInfo.numTests; i++)
    {
        do
        {
            printf("Enter grade for test %d: ", i + 1);
            scanf("%f", &g);
            isGInvalid = !(g >= MIN_GRADE && g <= MAX_GRADE);
            if (isGInvalid)
            {
                printf("Error: Entry must be between 0.0 and 10.0\n");
            }
        } while (isGInvalid);

        g = (float)((int)(g * GRADE_SCALE + ROUND_HALF_OFFSET)) / GRADE_SCALE;
        gradeInfo.grades[i] = g;
    }

    gradeInfo = syncGradeSummary(gradeInfo);
    return gradeInfo;
}

void printGrades(GradeInfo gradeInfo)
{
    for (int j = 0; j < gradeInfo.numTests; j++)
    {
        printf("%.1f", gradeInfo.grades[j]);
        if (j < gradeInfo.numTests - 1)
        {
            printf(", ");
        }
    }
}

void printGradeInfo(GradeInfo gradeInfo)
{
    if (!isGradeInfoValid(gradeInfo))
    {
        gradeInfo = syncGradeSummary(gradeInfo);
    }

    float avg = calculateAvg(gradeInfo);
    printf("Grades: ");
    printGrades(gradeInfo);
    printf(" | Sum: %.1f, Avg: %.1f\n", gradeInfo.finalSum, avg);
    printf("Letter Grade: %s | 4.0 Scale: %.1f\n", gradeInfo.letterGrade, convertLetterToGpa4(gradeInfo.letterGrade));
}

Subject readSubject(void)
{
    Subject subject;

    readValidString(subject.classCode, MAX_CLASS_CODE_LEN, false, PROMPT_CLASS_CODE);
    readValidString(subject.subjectName, MAX_SUBJECT_NAME_LEN, true, PROMPT_SUBJECT_NAME);
    subject.teacher = readTeacher();
    subject.credits = readValidInput(MIN_CREDITS, MAX_CREDITS, PROMPT_CREDITS);
    subject.semester = readValidInput(MIN_SEMESTER, MAX_SEMESTER, PROMPT_SEMESTER);
    subject.schedule = readSchedule();
    subject.attendance = readAttendance();
    subject.gradeInfo = readGradeInfo();
    subject.period = readPeriod();

    return subject;
}

SubjectList readSubjectList(void)
{
    SubjectList subjectList;
    subjectList.numSubjects = readValidInput(MIN_SUBJECTS, MAX_SUBJECTS, PROMPT_NUM_SUBJECTS);

    for (int i = 0; i < subjectList.numSubjects; i++)
    {
        printf("\n--- Subject %d ---\n", i + 1);

        clearInputBuffer();
        subjectList.subjects[i] = readSubject();
    }

    return subjectList;
}

void printSubjectInfo(Subject subject, int subjectIndex)
{
    printf("\n--- Subject %d ---\n", subjectIndex + 1);
    printf("Class Code: %s | Subject Name: %s\n", subject.classCode, subject.subjectName);
    printTeacherInfo(subject.teacher);
    printf("Your subject's credits currently: %d\n", subject.credits);
    printf("Current semester: %d\n", subject.semester);
    printf("Number of studying days per week: %d\n", subject.schedule.numSessions);

    printf("Schedule: ");
    printSchedule(subject.schedule);
    printf("\n");

    printAttendanceInfo(subject.attendance);
    printGradeInfo(subject.gradeInfo);
    printPeriod(subject.period);
}

void printAllSubjects(SubjectList subjectList)
{
    printf("\n=== All Recorded Subjects ===\n");
    if (subjectList.numSubjects == 0)
    {
        printf("No subjects available.\n");
        return;
    }
    for (int i = 0; i < subjectList.numSubjects; i++)
    {
        printSubjectInfo(subjectList.subjects[i], i);
    }
}

void printSubjectsBySemester(SubjectList subjectList, int searchSemester)
{
    int foundSubjects = 0;
    int totalCredits = 0;

    printf("\n=== Subjects in Semester %d ===\n", searchSemester);
    if (subjectList.numSubjects == 0)
    {
        printf("No subjects available.\n");
        return;
    }
    for (int i = 0; i < subjectList.numSubjects; i++)
    {
        if (subjectList.subjects[i].semester == searchSemester)
        {
            foundSubjects++;
            totalCredits += subjectList.subjects[i].credits;
            printSubjectInfo(subjectList.subjects[i], i);
        }
    }

    if (foundSubjects == 0)
    {
        printf("No subjects found for this semester.\n");
    }
    else
    {
        printf("Total credits for semester %d: %d\n", searchSemester, totalCredits);
    }
}

void printExactDate(Date date)
{
    printf("%02d/%02d/%04d\n", date.day, date.month, date.year);
}

void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

void trimWhitespace(char str[])
{
    int start = 0;
    while (str[start] == ' ' || str[start] == '\t')
    {
        start++;
    }

    int len = (int)strlen(str);
    int end = len - 1;
    while (end >= start && (str[end] == ' ' || str[end] == '\t'))
    {
        end--;
    }

    int newLen = 0;
    for (int i = start; i <= end; i++)
    {
        str[newLen] = str[i];
        newLen++;
    }
    str[newLen] = '\0';
}

bool hasWhitespace(char str[])
{
    int len = (int)strlen(str);
    for (int i = 0; i < len; i++)
    {
        if (str[i] == ' ' || str[i] == '\t')
        {
            return true;
        }
    }
    return false;
}

void readValidString(char dest[], int maxLen, bool allowInternalSpaces, int promptId)
{
    char buffer[INPUT_BUFFER_SIZE];
    bool isInvalid;

    do
    {
        if (promptId == PROMPT_CLASS_CODE)
        {
            printf("Enter class code: ");
        }
        else
        {
            printf("Enter subject name: ");
        }

        if (fgets(buffer, (int)sizeof(buffer), stdin) == NULL)
        {
            dest[0] = '\0';
            return;
        }

        int len = (int)strlen(buffer);
        bool isBufferOverflow = (len == (int)sizeof(buffer) - 1 && buffer[len - 1] != '\n');
        if (isBufferOverflow)
        {
            clearInputBuffer();
        }
        else if (len > 0 && buffer[len - 1] == '\n')
        {
            buffer[len - 1] = '\0';
            len--;
        }

        if (len > 0 && buffer[len - 1] == '\r')
        {
            buffer[len - 1] = '\0';
        }

        trimWhitespace(buffer);
        int trimmedLen = (int)strlen(buffer);

        bool isLengthValid = (trimmedLen >= 1 && trimmedLen <= maxLen);
        bool isSpaceValid = allowInternalSpaces || !hasWhitespace(buffer);
        isInvalid = isBufferOverflow || !isLengthValid || !isSpaceValid;

        if (isInvalid)
        {
            printf("Error: not valid, please retry.\n");
        }
    } while (isInvalid);

    strcpy(dest, buffer);
}

void assignLetterGrade(char letterGrade[], float avg)
{
    if (avg >= MIN_GRADE_A_PLUS)
    {
        strcpy(letterGrade, "A+");
    }
    else if (avg >= MIN_GRADE_A)
    {
        strcpy(letterGrade, "A");
    }
    else if (avg >= MIN_GRADE_B_PLUS)
    {
        strcpy(letterGrade, "B+");
    }
    else if (avg >= MIN_GRADE_B)
    {
        strcpy(letterGrade, "B");
    }
    else if (avg >= MIN_GRADE_C_PLUS)
    {
        strcpy(letterGrade, "C+");
    }
    else if (avg >= MIN_GRADE_C)
    {
        strcpy(letterGrade, "C");
    }
    else if (avg >= MIN_GRADE_D_PLUS)
    {
        strcpy(letterGrade, "D+");
    }
    else if (avg >= MIN_GRADE_D)
    {
        strcpy(letterGrade, "D");
    }
    else
    {
        strcpy(letterGrade, "F");
    }
}

float convertLetterToGpa4(const char letterGrade[])
{
    if (strcmp(letterGrade, "A+") == 0)
    {
        return GPA4_A_PLUS;
    }
    if (strcmp(letterGrade, "A") == 0)
    {
        return GPA4_A;
    }
    if (strcmp(letterGrade, "B+") == 0)
    {
        return GPA4_B_PLUS;
    }
    if (strcmp(letterGrade, "B") == 0)
    {
        return GPA4_B;
    }
    if (strcmp(letterGrade, "C+") == 0)
    {
        return GPA4_C_PLUS;
    }
    if (strcmp(letterGrade, "C") == 0)
    {
        return GPA4_C;
    }
    if (strcmp(letterGrade, "D+") == 0)
    {
        return GPA4_D_PLUS;
    }
    if (strcmp(letterGrade, "D") == 0)
    {
        return GPA4_D;
    }
    if (strcmp(letterGrade, "F") == 0)
    {
        return GPA4_F;
    }
    return GPA4_INVALID;
}

void printGradebook(SubjectList subjectList)
{
    if (subjectList.numSubjects == 0)
    {
        printf("No subjects available.\n");
        return;
    }
    printf("\n=== Multi-Subject Gradebook ===\n");
    for (int i = 0; i < subjectList.numSubjects; i++)
    {
        GradeInfo gradeInfo = subjectList.subjects[i].gradeInfo;
        if (!isGradeInfoValid(gradeInfo))
        {
            gradeInfo = syncGradeSummary(gradeInfo);
        }

        float avg = calculateAvg(gradeInfo);
        float gpa4 = convertLetterToGpa4(gradeInfo.letterGrade);
        printf("Subject %d | Class Code: %s | Subject Name: %s | Grades: ", i + 1, subjectList.subjects[i].classCode, subjectList.subjects[i].subjectName);
        printGrades(gradeInfo);
        printf(" | Avg: %.1f | Letter Grade: %s | 4.0 Scale: %.1f\n", avg, gradeInfo.letterGrade, gpa4);
    }
}

void printSemesterGpa(SubjectList subjectList, int searchS)
{
    if (subjectList.numSubjects == 0)
    {
        printf("No subjects available.\n");
        return;
    }
    int foundSubjects = 0;
    int totalCredits = 0;
    long long gpaScaleFactor = COMMON_TEST_MULTIPLE / GPA_SCALE_DIVISOR;
    long long weightedSumScaled = 0;

    for (int i = 0; i < subjectList.numSubjects; i++)
    {
        if (subjectList.subjects[i].semester == searchS)
        {
            GradeInfo gradeInfo = subjectList.subjects[i].gradeInfo;
            if (!isGradeInfoValid(gradeInfo))
            {
                gradeInfo = syncGradeSummary(gradeInfo);
            }

            long long sum10 = (long long)(gradeInfo.finalSum * GRADE_SCALE + ROUND_HALF_OFFSET);
            foundSubjects++;
            weightedSumScaled += sum10 * subjectList.subjects[i].credits * (COMMON_TEST_MULTIPLE / gradeInfo.numTests);
            totalCredits += subjectList.subjects[i].credits;
        }
    }

    if (foundSubjects == 0)
    {
        printf("No subjects found for this semester.\n");
    }
    else if (totalCredits == 0)
    {
        printf("Cannot calculate GPA (total credits is 0).\n");
    }
    else
    {
        long long denominator = gpaScaleFactor * totalCredits;
        long long gpa100 = (ROUND_DOUBLE_FACTOR * weightedSumScaled + denominator) / (ROUND_DOUBLE_FACTOR * denominator);
        printf("Semester %d GPA: %lld.%02lld\n", searchS, gpa100 / GPA_DECIMAL_BASE, gpa100 % GPA_DECIMAL_BASE);
    }
}

int readTrimmedLine(char buffer[], int bufferSize)
{
    if (fgets(buffer, bufferSize, stdin) == NULL)
    {
        buffer[0] = '\0';
        return READ_LINE_EOF;
    }

    int len = (int)strlen(buffer);
    bool isBufferOverflow = (len == bufferSize - 1 && buffer[len - 1] != '\n');
    if (isBufferOverflow)
    {
        clearInputBuffer();
        buffer[0] = '\0';
        return READ_LINE_OVERFLOW;
    }

    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
        len--;
    }

    if (len > 0 && buffer[len - 1] == '\r')
    {
        buffer[len - 1] = '\0';
    }

    trimWhitespace(buffer);
    return READ_LINE_OK;
}

bool isValidPhoneNumber(const char phone[])
{
    int len = (int)strlen(phone);
    if (len != TEACHER_PHONE_LEN)
    {
        return false;
    }

    for (int i = 0; i < len; i++)
    {
        if (phone[i] < '0' || phone[i] > '9')
        {
            return false;
        }
    }

    return true;
}

bool isValidEmail(const char email[])
{
    int len = (int)strlen(email);
    if (len < MIN_STRING_LEN || len > MAX_TEACHER_EMAIL_LEN)
    {
        return false;
    }

    if (email[0] == '.' || email[len - 1] == '.')
    {
        return false;
    }

    int atCount = 0;
    int atIndex = INDEX_NOT_FOUND;

    for (int i = 0; i < len; i++)
    {
        if (isspace((unsigned char)email[i]))
        {
            return false;
        }
        if (email[i] == '@')
        {
            atCount++;
            atIndex = i;
        }
    }

    if (atCount != REQUIRED_AT_COUNT || atIndex < MIN_STRING_LEN)
    {
        return false;
    }

    int firstDotAfterAt = INDEX_NOT_FOUND;
    int lastDotAfterAt = INDEX_NOT_FOUND;

    for (int i = atIndex + 1; i < len; i++)
    {
        if (email[i] == '.')
        {
            if (firstDotAfterAt == INDEX_NOT_FOUND)
            {
                firstDotAfterAt = i;
            }
            lastDotAfterAt = i;
        }
    }

    if (firstDotAfterAt == INDEX_NOT_FOUND)
    {
        return false;
    }

    bool hasCharBetweenAtAndDot = (firstDotAfterAt > atIndex + 1);
    bool hasCharAfterLastDot = (lastDotAfterAt < len - 1);
    return hasCharBetweenAtAndDot && hasCharAfterLastDot;
}

void readTeacherName(char dest[])
{
    char buffer[INPUT_BUFFER_SIZE];
    bool isInvalid;

    do
    {
        printf("Enter teacher name: ");
        int status = readTrimmedLine(buffer, (int)sizeof(buffer));
        if (status == READ_LINE_EOF)
        {
            dest[0] = '\0';
            return;
        }

        int len = (int)strlen(buffer);
        if (status == READ_LINE_OVERFLOW || len > MAX_TEACHER_NAME_LEN)
        {
            printf("Error: Teacher name cannot exceed %d characters, please retry.\n", MAX_TEACHER_NAME_LEN);
            isInvalid = true;
        }
        else if (len < MIN_STRING_LEN)
        {
            printf("Error: Teacher name cannot be empty, please retry.\n");
            isInvalid = true;
        }
        else
        {
            isInvalid = false;
        }
    } while (isInvalid);

    strcpy(dest, buffer);
}

void readTeacherPhone(char dest[])
{
    char buffer[INPUT_BUFFER_SIZE];
    bool isInvalid;

    do
    {
        printf("Enter teacher phone number: ");
        int status = readTrimmedLine(buffer, (int)sizeof(buffer));
        if (status == READ_LINE_EOF)
        {
            dest[0] = '\0';
            return;
        }

        isInvalid = (status != READ_LINE_OK) || !isValidPhoneNumber(buffer);
        if (isInvalid)
        {
            printf("Error: Invalid phone number, please retry.\n");
        }
    } while (isInvalid);

    strcpy(dest, buffer);
}

void readTeacherEmail(char dest[])
{
    char buffer[INPUT_BUFFER_SIZE];
    bool isInvalid;

    do
    {
        printf("Enter teacher email: ");
        int status = readTrimmedLine(buffer, (int)sizeof(buffer));
        if (status == READ_LINE_EOF)
        {
            dest[0] = '\0';
            return;
        }

        isInvalid = (status != READ_LINE_OK) || !isValidEmail(buffer);
        if (isInvalid)
        {
            printf("Error: Invalid email format, please retry.\n");
        }
    } while (isInvalid);

    strcpy(dest, buffer);
}

Teacher readTeacher(void)
{
    Teacher teacher;
    readTeacherName(teacher.name);
    readTeacherPhone(teacher.phone);
    readTeacherEmail(teacher.email);
    return teacher;
}

void printTeacherInfo(Teacher teacher)
{
    printf("Teacher: %s | Phone: %s | Email: %s\n", teacher.name, teacher.phone, teacher.email);
}

void printClassCodeList(SubjectList subjectList)
{
    printf("\n=== Class Code & Subject Name List ===\n");
    if (subjectList.numSubjects == 0)
    {
        printf("No subjects available.\n");
        return;
    }
    for (int i = 0; i < subjectList.numSubjects; i++)
    {
        printf("%d. [%s] - %s\n", i + 1, subjectList.subjects[i].classCode, subjectList.subjects[i].subjectName);
    }
}

void readSearchClassCode(char dest[])
{
    char buffer[INPUT_BUFFER_SIZE];
    bool isInvalid;

    do
    {
        printf("Enter class code to search: ");
        int status = readTrimmedLine(buffer, (int)sizeof(buffer));
        if (status == READ_LINE_EOF)
        {
            dest[0] = '\0';
            return;
        }

        int len = (int)strlen(buffer);
        if (status == READ_LINE_OVERFLOW || len > MAX_CLASS_CODE_LEN)
        {
            printf("Error: Class code cannot exceed %d characters, please retry.\n", MAX_CLASS_CODE_LEN);
            isInvalid = true;
        }
        else if (len < MIN_STRING_LEN)
        {
            printf("Error: Class code cannot be empty, please retry.\n");
            isInvalid = true;
        }
        else
        {
            isInvalid = false;
        }
    } while (isInvalid);

    strcpy(dest, buffer);
}

void searchSubjectByClassCode(SubjectList subjectList, const char searchCode[])
{
    int foundCount = 0;

    printf("\n=== Search Result for Class Code: %s ===\n", searchCode);
    if (subjectList.numSubjects == 0)
    {
        printf("No subjects available.\n");
        return;
    }
    for (int i = 0; i < subjectList.numSubjects; i++)
    {
        if (strcmp(subjectList.subjects[i].classCode, searchCode) == 0)
        {
            foundCount++;
            printSubjectInfo(subjectList.subjects[i], i);
        }
    }

    if (foundCount == 0)
    {
        printf("No subject found with class code: %s.\n", searchCode);
    }
}

bool isDateBefore(Date firstDate, Date secondDate)
{
    if (firstDate.year != secondDate.year)
    {
        return (firstDate.year < secondDate.year);
    }
    if (firstDate.month != secondDate.month)
    {
        return (firstDate.month < secondDate.month);
    }
    return (firstDate.day < secondDate.day);
}

int findSubjectIndexByClassCode(SubjectList subjectList, const char targetClassCode[])
{
    for (int i = 0; i < subjectList.numSubjects; i++)
    {
        if (strcmp(subjectList.subjects[i].classCode, targetClassCode) == 0)
        {
            return i;
        }
    }
    return INDEX_NOT_FOUND;
}

SubjectList addSubject(SubjectList subjectList)
{
    printf("\n=== Add Subject ===\n");
    if (subjectList.numSubjects >= MAX_SUBJECTS)
    {
        printf("Cannot add subject: list is full (maximum %d subjects).\n", MAX_SUBJECTS);
        return subjectList;
    }

    subjectList.subjects[subjectList.numSubjects] = readSubject();
    clearInputBuffer();
    subjectList.numSubjects++;

    printf("Subject added successfully.\n");
    return subjectList;
}

Subject editSubjectSection(Subject subject, int editChoice)
{
    switch (editChoice)
    {
        case EDIT_CHOICE_BASIC:
            readValidString(subject.classCode, MAX_CLASS_CODE_LEN, false, PROMPT_CLASS_CODE);
            readValidString(subject.subjectName, MAX_SUBJECT_NAME_LEN, true, PROMPT_SUBJECT_NAME);
            subject.credits = readValidInput(MIN_CREDITS, MAX_CREDITS, PROMPT_CREDITS);
            subject.semester = readValidInput(MIN_SEMESTER, MAX_SEMESTER, PROMPT_SEMESTER);
            clearInputBuffer();
            break;
        case EDIT_CHOICE_SCHEDULE:
            subject.schedule = readSchedule();
            clearInputBuffer();
            break;
        case EDIT_CHOICE_PERIOD:
            subject.period = readPeriod();
            clearInputBuffer();
            break;
        case EDIT_CHOICE_TEACHER:
            subject.teacher = readTeacher();
            break;
        case EDIT_CHOICE_ATTENDANCE:
            subject.attendance = readAttendance();
            clearInputBuffer();
            break;
        case EDIT_CHOICE_GRADE_INFO:
            subject.gradeInfo = readGradeInfo();
            clearInputBuffer();
            break;
        case EDIT_CHOICE_ALL:
            subject = readSubject();
            clearInputBuffer();
            break;
        default:
            break;
    }

    return subject;
}

SubjectList editSubject(SubjectList subjectList)
{
    printf("\n=== Edit Subject ===\n");
    if (subjectList.numSubjects == 0)
    {
        printf("No subjects available to edit.\n");
        return subjectList;
    }

    char targetClassCode[CLASS_CODE_SIZE];
    readValidString(targetClassCode, MAX_CLASS_CODE_LEN, false, PROMPT_CLASS_CODE);

    int idx = findSubjectIndexByClassCode(subjectList, targetClassCode);
    if (idx == INDEX_NOT_FOUND)
    {
        printf("No subject found with class code: %s.\n", targetClassCode);
        return subjectList;
    }

    int editChoice = readValidInput(EDIT_CHOICE_BASIC, EDIT_CHOICE_ALL, PROMPT_EDIT_CHOICE);
    clearInputBuffer();

    subjectList.subjects[idx] = editSubjectSection(subjectList.subjects[idx], editChoice);
    printf("Subject updated successfully.\n");
    return subjectList;
}

SubjectList deleteSubject(SubjectList subjectList)
{
    printf("\n=== Delete Subject ===\n");
    if (subjectList.numSubjects == 0)
    {
        printf("No subjects available to delete.\n");
        return subjectList;
    }

    char targetClassCode[CLASS_CODE_SIZE];
    readValidString(targetClassCode, MAX_CLASS_CODE_LEN, false, PROMPT_CLASS_CODE);

    int idx = findSubjectIndexByClassCode(subjectList, targetClassCode);
    if (idx == INDEX_NOT_FOUND)
    {
        printf("No subject found with class code: %s.\n", targetClassCode);
        return subjectList;
    }

    Date currentDate = readExactDate(PROMPT_CURRENT_DATE);
    clearInputBuffer();

    if (!isDateBefore(currentDate, subjectList.subjects[idx].period.beginDate))
    {
        printf("Cannot delete subject: subject has already started.\n");
        return subjectList;
    }

    for (int j = idx; j < subjectList.numSubjects - 1; j++)
    {
        subjectList.subjects[j] = subjectList.subjects[j + 1];
    }
    subjectList.numSubjects--;

    printf("Subject deleted successfully.\n");
    return subjectList;
}