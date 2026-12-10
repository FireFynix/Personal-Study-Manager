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
#define WEEKDAY_MONDAY 2
#define WEEKDAY_TUESDAY 3
#define WEEKDAY_WEDNESDAY 4
#define WEEKDAY_THURSDAY 5
#define WEEKDAY_FRIDAY 6
#define WEEKDAY_SATURDAY 7
#define WEEKDAY_SUNDAY 8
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
#define ATTENDANCE_PACK_BASE 100
#define SCHEDULE_WEEKDAY_MULT 100000000
#define SCHEDULE_START_HOUR_MULT 1000000
#define SCHEDULE_START_MIN_MULT 10000
#define SCHEDULE_END_HOUR_MULT 100
#define SCHEDULE_FIELD_MOD 100
#define DATE_YEAR_MULT 10000
#define DATE_MONTH_MULT 100
#define DATE_FIELD_MOD 100
#define PERIOD_DATE_MULT 100000000LL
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

#define PROMPT_BEGIN_DATE 1
#define PROMPT_END_DATE 2
#define PROMPT_CLASS_CODE 1
#define PROMPT_SUBJECT_NAME 2
#define DAY_INDEX_FIRST 1
#define DAY_INDEX_SECOND 2

float calculateSum(float grades[], int n);
float calculateAvg(int n, float sum);
bool isTimeInvalid(int h1, int m1, int h2, int m2);
void printWeekday(int w);
bool isSessionInvalid(int t, int a);
float calculateAbsentRate(int t, int a);
int readValidInput(int min, int max, int promptId);
int readAttendance(void);
int readExactSchedule(int weekday);
void printDecodedSchedule(int eT);
void readSchedule(int eT[], int d);
void printSchedule(int eT[], int d);
bool isDateInvalid(int d, int m, int y);
bool isPeriodInvalid(int beginDate, int endDate);
int readExactDate(int promptId);
void readGrades(float grades[], int n);
long long readPeriod(void);
void printExactDate(int dateVal);
void printGrades(float grades[], int numTests);
void clearInputBuffer(void);
void trimWhitespace(char str[]);
bool hasWhitespace(char str[]);

void readValidString(char dest[], int maxLen, bool allowInternalSpaces, int promptId);
void assignLetterGrade(char letterGrade[], float avg);
float convertLetterToGpa4(const char letterGrade[]);
void printGradebook(char classCodes[][CLASS_CODE_SIZE], char subjectNames[][SUBJECT_NAME_SIZE], int numTests[], float grades[][MAX_TESTS], float finalAvg[], char letterGrades[][LETTER_GRADE_SIZE], int numSubjects);
void printSemesterGpa(int semesters[], int credits[], float finalSum[], int numTests[], int numSubjects, int searchS);  
int readTrimmedLine(char buffer[], int bufferSize);
bool isValidPhoneNumber(const char phone[]);
bool isValidEmail(const char email[]);
void readTeacherName(char dest[]);
void readTeacherPhone(char dest[]);
void readTeacherEmail(char dest[]);
void printTeacherInfo(const char name[], const char phone[], const char email[]);
void printClassCodeList(char classCodes[][CLASS_CODE_SIZE], char subjectNames[][SUBJECT_NAME_SIZE], int numSubjects);
void readSearchClassCode(char dest[]);
void searchSubjectByClassCode(
    char classCodes[][CLASS_CODE_SIZE],
    char subjectNames[][SUBJECT_NAME_SIZE],
    char teacherNames[][TEACHER_NAME_SIZE],
    char teacherPhones[][TEACHER_PHONE_SIZE],
    char teacherEmails[][TEACHER_EMAIL_SIZE],
    int credits[],
    int semesters[],
    int d[],
    int eT[][MAX_STUDY_DAYS],
    int t[],
    int a[],
    float r[],
    int numTests[],
    float grades[][MAX_TESTS],
    float finalSum[],
    float finalAvg[],
    char letterGrades[][LETTER_GRADE_SIZE],
    int beginningDate[],
    int endingDate[],
    int numSubjects,
    const char searchCode[]);

int main(void)
{
    int numSubjects = readValidInput(MIN_SUBJECTS, MAX_SUBJECTS, PROMPT_NUM_SUBJECTS);
    char classCodes[MAX_SUBJECTS][CLASS_CODE_SIZE];
    char subjectNames[MAX_SUBJECTS][SUBJECT_NAME_SIZE];
    int credits[MAX_SUBJECTS];
    int semesters[MAX_SUBJECTS];
    int d[MAX_SUBJECTS];
    int eT[MAX_SUBJECTS][MAX_STUDY_DAYS];
    int t[MAX_SUBJECTS];
    int a[MAX_SUBJECTS];
    float r[MAX_SUBJECTS];
    int numTests[MAX_SUBJECTS];
    float grades[MAX_SUBJECTS][MAX_TESTS];
    float finalSum[MAX_SUBJECTS];
    float finalAvg[MAX_SUBJECTS];                        
    char letterGrades[MAX_SUBJECTS][LETTER_GRADE_SIZE];
    int beginningDate[MAX_SUBJECTS];
    int endingDate[MAX_SUBJECTS];
    char teacherNames[MAX_SUBJECTS][TEACHER_NAME_SIZE];
    char teacherPhones[MAX_SUBJECTS][TEACHER_PHONE_SIZE];
    char teacherEmails[MAX_SUBJECTS][TEACHER_EMAIL_SIZE];
    
    for (int i = 0; i < numSubjects; i++)
    {
        printf("\n--- Subject %d ---\n", i + 1);

        clearInputBuffer();
        readValidString(classCodes[i], MAX_CLASS_CODE_LEN, false, PROMPT_CLASS_CODE);
        readValidString(subjectNames[i], MAX_SUBJECT_NAME_LEN, true, PROMPT_SUBJECT_NAME);
        readTeacherName(teacherNames[i]);
        readTeacherPhone(teacherPhones[i]);
        readTeacherEmail(teacherEmails[i]);
        credits[i] = readValidInput(MIN_CREDITS, MAX_CREDITS, PROMPT_CREDITS);
        semesters[i] = readValidInput(MIN_SEMESTER, MAX_SEMESTER, PROMPT_SEMESTER);
        d[i] = readValidInput(MIN_STUDY_DAYS, MAX_STUDY_DAYS, PROMPT_STUDY_DAYS);

        readSchedule(eT[i], d[i]);

        int attendanceData = readAttendance();
        t[i] = attendanceData / ATTENDANCE_PACK_BASE;
        a[i] = attendanceData % ATTENDANCE_PACK_BASE;
        r[i] = calculateAbsentRate(t[i], a[i]);

        numTests[i] = readValidInput(MIN_TESTS, MAX_TESTS, PROMPT_NUM_TESTS);
        readGrades(grades[i], numTests[i]);

        finalSum[i] = calculateSum(grades[i], numTests[i]);
        finalAvg[i] = calculateAvg(numTests[i], finalSum[i]);
        assignLetterGrade(letterGrades[i], finalAvg[i]);

        long long periodData = readPeriod();
        beginningDate[i] = (int)(periodData / PERIOD_DATE_MULT);
        endingDate[i] = (int)(periodData % PERIOD_DATE_MULT);
    }

    printf("\n");
    int searchS = readValidInput(MIN_SEMESTER, MAX_SEMESTER, PROMPT_SEARCH_SEMESTER);

    int foundCount = 0;
    int totalCredits = 0;

    printf("\n=== Subjects in Semester %d ===\n", searchS);
    for (int i = 0; i < numSubjects; i++)
    {
        if (semesters[i] == searchS)
        {
            foundCount++;
            totalCredits += credits[i];

            printf("\n--- Subject %d ---\n", i + 1);
            printf("Class Code: %s | Subject Name: %s\n", classCodes[i], subjectNames[i]);
            printTeacherInfo(teacherNames[i], teacherPhones[i], teacherEmails[i]);
            printf("Your subject's credits currently: %d\n", credits[i]);
            printf("Current semester: %d\n", semesters[i]);
            printf("Number of studying days per week: %d\n", d[i]);

            printf("Schedule: ");
            printSchedule(eT[i], d[i]);
            printf("\n");

            printf("Total sessions: %d, Absent sessions: %d | Non - Attendance Rate: %.2f%%\n", t[i], a[i], r[i]);

            printf("Grades: ");
            printGrades(grades[i], numTests[i]);
            printf(" | Sum: %.1f, Avg: %.1f\n", finalSum[i], finalAvg[i]);
            printf("Letter Grade: %s | 4.0 Scale: %.1f\n", letterGrades[i], convertLetterToGpa4(letterGrades[i]));
            
            printf("Beginning time: ");
            printExactDate(beginningDate[i]);
            printf("Ending time: ");
            printExactDate(endingDate[i]);
        }
    }

    if (foundCount == 0)
    {
        printf("No subjects found for this semester.\n");
    }
    printf("Total credits for semester %d: %d\n", searchS, totalCredits);

    printGradebook(classCodes, subjectNames, numTests, grades, finalAvg, letterGrades, numSubjects);

    printSemesterGpa(semesters, credits, finalSum, numTests, numSubjects, searchS);

    printClassCodeList(classCodes, subjectNames, numSubjects);

    printf("\n");
    clearInputBuffer();
    char searchCode[CLASS_CODE_SIZE];
    readSearchClassCode(searchCode);
    searchSubjectByClassCode(
        classCodes, subjectNames, teacherNames, teacherPhones, teacherEmails,
        credits, semesters, d, eT, t, a, r,
        numTests, grades, finalSum, finalAvg, letterGrades,
        beginningDate, endingDate, numSubjects, searchCode);

    return 0;
}

float calculateSum(float grades[], int n)
{
    float sum = MIN_GRADE;
    for (int i = 0; i < n; i++)
    {
        sum += grades[i];
    }
    return sum;
}

float calculateAvg(int n, float sum)
{
    if (n == 0)
    {
        return MIN_GRADE;
    }
    int sum10 = (int)(sum * GRADE_SCALE + ROUND_HALF_OFFSET);
    int avg10 = (ROUND_DOUBLE_FACTOR * sum10 + n) / (ROUND_DOUBLE_FACTOR * n);
    return (float)avg10 / GRADE_SCALE;
}

bool isTimeInvalid(int h1, int m1, int h2, int m2)
{
    bool isStartHourValid   = h1 >= MIN_HOUR && h1 <= MAX_HOUR;
    bool isEndHourValid     = h2 >= MIN_HOUR && h2 <= MAX_HOUR;
    bool isStartMinuteValid = m1 >= MIN_MINUTE && m1 <= MAX_MINUTE;
    bool isEndMinuteValid   = m2 >= MIN_MINUTE && m2 <= MAX_MINUTE;
    bool isEndAfterStart    = (h2 * MINUTES_PER_HOUR + m2) > (h1 * MINUTES_PER_HOUR + m1);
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

bool isSessionInvalid(int t, int a)
{
    return !((t >= MIN_SESSIONS && t <= MAX_SESSIONS) && (a >= MIN_SESSIONS && a <= MAX_SESSIONS) && (t - a >= MIN_SESSIONS));
}

float calculateAbsentRate(int t, int a)
{
    if (t == 0)
    {
        return ZERO_ABSENT_RATE;
    }
    return ((float)a / (float)t) * PERCENT_SCALE;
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

int readAttendance(void)
{
    int t, a;
    bool isTAInvalid;
    do
    {
        t = readValidInput(MIN_SESSIONS, MAX_SESSIONS, PROMPT_TOTAL_SESSIONS);
        a = readValidInput(MIN_SESSIONS, MAX_SESSIONS, PROMPT_ABSENT_SESSIONS);

        isTAInvalid = isSessionInvalid(t, a);
        if (isTAInvalid)
        {
            printf("Error: Not valid, retry.\n");
        }
    } while (isTAInvalid);

    return (t * ATTENDANCE_PACK_BASE + a);
}

int readExactSchedule(int weekday)
{
    int promptId = (weekday == DAY_INDEX_FIRST) ? PROMPT_WEEKDAY_DAY1 : ((weekday == DAY_INDEX_SECOND) ? PROMPT_WEEKDAY_DAY2 : PROMPT_WEEKDAY_DAY3);
    int w = readValidInput(MIN_WEEKDAY, MAX_WEEKDAY, promptId);

    int h1, m1, h2, m2;
    bool isInvalidTime;

    do
    {
        printf("Enter start time (h1, m1) and end time (h2, m2): ");
        scanf("%d %d %d %d", &h1, &m1, &h2, &m2);
        isInvalidTime = isTimeInvalid(h1, m1, h2, m2);
        if (isInvalidTime)
        {
            printf("Error: not valid, please retry.\n");
        }
    } while (isInvalidTime);

    return (w * SCHEDULE_WEEKDAY_MULT + h1 * SCHEDULE_START_HOUR_MULT + m1 * SCHEDULE_START_MIN_MULT + h2 * SCHEDULE_END_HOUR_MULT + m2);
}

void printDecodedSchedule(int eT)
{
    int m2 = eT % SCHEDULE_FIELD_MOD;
    int h2 = (eT / SCHEDULE_END_HOUR_MULT) % SCHEDULE_FIELD_MOD;
    int m1 = (eT / SCHEDULE_START_MIN_MULT) % SCHEDULE_FIELD_MOD;
    int h1 = (eT / SCHEDULE_START_HOUR_MULT) % SCHEDULE_FIELD_MOD;
    int w  = eT / SCHEDULE_WEEKDAY_MULT;

    printWeekday(w);
    printf(" %02d:%02d - %02d:%02d", h1, m1, h2, m2);
}

void readSchedule(int eT[], int d)
{
    for (int i = 0; i < d; i++)
    {
        eT[i] = readExactSchedule(i + 1);
    }
}

void printSchedule(int eT[], int d)
{
    for (int i = 0; i < d; i++)
    {
        printDecodedSchedule(eT[i]);
        if (i < d - 1)
        {
            printf(", ");
        }
    }
}

bool isDateInvalid(int d, int m, int y)
{
    if (y < MIN_YEAR || y > MAX_YEAR || m < MIN_MONTH || m > MAX_MONTH || d < MIN_DAY)
    {
        return true;
    }
    if (m == MONTH_APR || m == MONTH_JUN || m == MONTH_SEP || m == MONTH_NOV)
    {
        return (d > MAX_DAY_SHORT_MONTH);
    }
    if (m == MONTH_FEB)
    {
        bool isLeap = (y % LEAP_DIV_4 == 0 && y % LEAP_DIV_100 != 0) || (y % LEAP_DIV_400 == 0);
        return (isLeap ? (d > MAX_DAY_FEB_LEAP) : (d > MAX_DAY_FEB_NORMAL));
    }
    return (d > MAX_DAY_LONG_MONTH);
}

bool isPeriodInvalid(int beginDate, int endDate)
{
    return (endDate <= beginDate);
}

int readExactDate(int promptId)
{
    int d, m, y;
    int currentDate;
    bool isInvDate;

    do
    {
        if (promptId == PROMPT_BEGIN_DATE)
        {
            printf("Enter beginning date (DD MM YYYY): ");
        }
        else
        {
            printf("Enter ending date (DD MM YYYY): ");
        }
        scanf("%d %d %d", &d, &m, &y);

        isInvDate = isDateInvalid(d, m, y);
        currentDate = y * DATE_YEAR_MULT + m * DATE_MONTH_MULT + d;

        if (isInvDate)
        {
            printf("Error, not valid, please retry.\n");
        }
    } while (isInvDate);

    return currentDate;
}

void readGrades(float grades[], int n)
{
    float g;
    bool isGInvalid;

    for (int i = 0; i < n; i++)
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
        grades[i] = g;
    }
}

long long readPeriod(void)
{
    int beginDate, endDate;
    bool isPeriodInv;

    do
    {
        beginDate = readExactDate(PROMPT_BEGIN_DATE);
        endDate = readExactDate(PROMPT_END_DATE);

        isPeriodInv = isPeriodInvalid(beginDate, endDate);

        if (isPeriodInv)
        {
            printf("Error, not valid, please retry.\n");
        }
    } while (isPeriodInv);

    return ((long long)beginDate * PERIOD_DATE_MULT + endDate);
}

void printExactDate(int dateVal)
{
    int y = dateVal / DATE_YEAR_MULT;
    int m = (dateVal / DATE_MONTH_MULT) % DATE_FIELD_MOD;
    int d = dateVal % DATE_FIELD_MOD;

    printf("%02d/%02d/%04d\n", d, m, y);
}

void printGrades(float grades[], int numTests)
{
    for (int j = 0; j < numTests; j++)
    {
        printf("%.1f", grades[j]);
        if (j < numTests - 1)
        {
            printf(", ");
        }
    }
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

void printGradebook(char classCodes[][CLASS_CODE_SIZE], char subjectNames[][SUBJECT_NAME_SIZE], int numTests[], float grades[][MAX_TESTS], float finalAvg[], char letterGrades[][LETTER_GRADE_SIZE], int numSubjects)
{
    printf("\n=== Multi-Subject Gradebook ===\n");
    for (int i = 0; i < numSubjects; i++)
    {
        float gpa4 = convertLetterToGpa4(letterGrades[i]);
        printf("Subject %d | Class Code: %s | Subject Name: %s | Grades: ", i + 1, classCodes[i], subjectNames[i]);
        printGrades(grades[i], numTests[i]);
        printf(" | Avg: %.1f | Letter Grade: %s | 4.0 Scale: %.1f\n", finalAvg[i], letterGrades[i], gpa4);
    }
}

void printSemesterGpa(int semesters[], int credits[], float finalSum[], int numTests[], int numSubjects, int searchS)
{
    int foundSubjects = 0;
    int totalCredits = 0;
    long long gpaScaleFactor = COMMON_TEST_MULTIPLE / GPA_SCALE_DIVISOR;
    long long weightedSumScaled = 0;

    for (int i = 0; i < numSubjects; i++)
    {
        if (semesters[i] == searchS)
        {
            long long sum10 = (long long)(finalSum[i] * GRADE_SCALE + ROUND_HALF_OFFSET);
            foundSubjects++;
            weightedSumScaled += sum10 * credits[i] * (COMMON_TEST_MULTIPLE / numTests[i]);
            totalCredits += credits[i];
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

void printTeacherInfo(const char name[], const char phone[], const char email[])
{
    printf("Teacher: %s | Phone: %s | Email: %s\n", name, phone, email);
}

void printClassCodeList(char classCodes[][CLASS_CODE_SIZE], char subjectNames[][SUBJECT_NAME_SIZE], int numSubjects)
{
    printf("\n=== Class Code & Subject Name List ===\n");
    for (int i = 0; i < numSubjects; i++)
    {
        printf("%d. [%s] - %s\n", i + 1, classCodes[i], subjectNames[i]);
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

void searchSubjectByClassCode(
    char classCodes[][CLASS_CODE_SIZE],
    char subjectNames[][SUBJECT_NAME_SIZE],
    char teacherNames[][TEACHER_NAME_SIZE],
    char teacherPhones[][TEACHER_PHONE_SIZE],
    char teacherEmails[][TEACHER_EMAIL_SIZE],
    int credits[],
    int semesters[],
    int d[],
    int eT[][MAX_STUDY_DAYS],
    int t[],
    int a[],
    float r[],
    int numTests[],
    float grades[][MAX_TESTS],
    float finalSum[],
    float finalAvg[],
    char letterGrades[][LETTER_GRADE_SIZE],
    int beginningDate[],
    int endingDate[],
    int numSubjects,
    const char searchCode[])
{
    int foundCount = 0;

    printf("\n=== Search Result for Class Code: %s ===\n", searchCode);
    for (int i = 0; i < numSubjects; i++)
    {
        if (strcmp(classCodes[i], searchCode) == 0)
        {
            foundCount++;

            printf("\n--- Subject %d ---\n", i + 1);
            printf("Class Code: %s | Subject Name: %s\n", classCodes[i], subjectNames[i]);
            printTeacherInfo(teacherNames[i], teacherPhones[i], teacherEmails[i]);
            printf("Your subject's credits currently: %d\n", credits[i]);
            printf("Current semester: %d\n", semesters[i]);
            printf("Number of studying days per week: %d\n", d[i]);

            printf("Schedule: ");
            printSchedule(eT[i], d[i]);
            printf("\n");

            printf("Total sessions: %d, Absent sessions: %d | Non - Attendance Rate: %.2f%%\n", t[i], a[i], r[i]);

            printf("Grades: ");
            printGrades(grades[i], numTests[i]);
            printf(" | Sum: %.1f, Avg: %.1f\n", finalSum[i], finalAvg[i]);
            printf("Letter Grade: %s | 4.0 Scale: %.1f\n", letterGrades[i], convertLetterToGpa4(letterGrades[i]));

            printf("Beginning time: ");
            printExactDate(beginningDate[i]);
            printf("Ending time: ");
            printExactDate(endingDate[i]);
        }
    }

    if (foundCount == 0)
    {
        printf("No subject found with class code: %s.\n", searchCode);
    }
}
