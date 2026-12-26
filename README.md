# PERSONAL STUDY MANAGER

## 1. Requirement
* Track student's learning subjects (time, weekdays, study period from beginning to end date, Class code, Teacher's info, Attendee's tracking progress, credits, semester)
* Calculate scores (tests, total, average, GPA, scoring letters, etc)
* Adjust list of studying subjects in that semester 
* Display list of asigned subjects in semesters

## 2. Project scope
* Track student's learning subjects:
    - Time: hour and minutes
    - Weekday: Monday, Tuesday , ... Sunday
    - Study period from beginning to end date
        - Course's beginning date (dd/mm/yyyy)
        - Course's final date (dd/mm/yyyy)
    - Class code
    - Teacher's info:
        - Name
        - Contact info:
            - Phone number
            - Email address    
    - Attendee's tracking progress
        - Numbers of days attending classes
        - Numbers of days absent from class      
        - Total percentage of days attending
    - Credits
    - Class in semester   
* Calculate scores:
    - In tests(individual test in total of 3 or 4 tests taken)
    - In total of all tests
    - In average of all tests
    - In GPA
    - In scoring letters (A/A+ to F)
* Adjust list of studying subjects in that semester:
    - Add new subjects
    - Remove subjects that will not attend(eligible 'til that subject starts)
    - Update information of subjects(in case of incorrect info)
* Display list of asigned subjects in semesters

## 3. Versions

### v0.20.0

#### 1. Requirements: RC014
- Tôi muốn thêm, sửa và xóa môn. Chỉ xóa được môn chưa đến ngày bắt đầu, so với ngày hôm nay do tôi nhập vào.

#### 2. Clarification
- Focus / Scope:
  - Extend the subject management system built on `SubjectList` (`subjects[10]` and `numSubjects`) from RC013 to support adding, editing, and deleting subjects.
  - Enforce the deletion rule: a subject can only be deleted if its beginning date (`period.beginDate`) has not yet arrived compared to today's date (`currentDate`) inputted by the user.
  - Preserve all existing structs, validation rules, and viewing/search features from RC013.
- Input:
  - Existing data reused from RC013: `subjectList` (`SubjectList`: `subjects[10]` and `numSubjects`, integer, range `[0; 10]`).
  - For Add Subject:
    - All fields of a new `Subject` (`classCode`, `subjectName`, `credits`, `semester`, `schedule`, `period`, `teacher`, `attendance`, `gradeInfo`) following RC013 types, ranges, and validation rules.
  - For Edit Subject:
    - Target class code (`targetClassCode`, string, length `[1; 19]` after trimming, no internal spaces).
    - Prompted only if a matching subject is found:
      - Section choice (`editChoice`, guaranteed to be integer, range `[1; 7]`): `1` = basic info, `2` = `schedule`, `3` = `period`, `4` = `teacher`, `5` = `attendance`, `6` = `gradeInfo`, `7` = all information.
      - New values for the chosen section(s), following RC013 validation rules.
  - For Delete Subject:
    - Target class code (`targetClassCode`, string, length `[1; 19]` after trimming, no internal spaces).
    - Prompted only if a matching subject is found:
      - Today's date (`currentDate`, `Date` struct: `day`, `month`, `year` — valid calendar date with leap-year rules, `year` in `[2026; 2032]`).
- Output:
  - Status messages:
    - Add: `"Subject added successfully."` or `"Cannot add subject: list is full (maximum 10 subjects)."`
    - Edit: `"Subject updated successfully."`, `"No subjects available to edit."`, or `"No subject found with class code: <targetClassCode>."`
    - Delete: `"Subject deleted successfully."`, `"No subjects available to delete."`, `"No subject found with class code: <targetClassCode>."`, or `"Cannot delete subject: subject has already started."`
  - Existing views reflect the updated `subjectList` (displaying `"No subjects available."` when `numSubjects == 0`).
- Business rules:
  - **Capacity & empty-list safety:** Maintain `numSubjects` within `[0; 10]`. When `numSubjects == 0`, existing views/searches display `"No subjects available."` without reading unused slots.
  - **Subject lookup (Edit & Delete):** Trim leading/trailing spaces from `targetClassCode` before validation (`length` in `[1; 19]`, no internal spaces; if invalid, display `"Error: not valid, please retry."` and re-prompt). Match against `subjects[i].classCode` (`0 <= i < numSubjects`) using exact, case-sensitive comparison and select the first matching index `idx`.
  - **Add Subject:**
    - If `numSubjects >= 10`: reject without prompting subject fields and keep `subjectList` unchanged.
    - If `numSubjects < 10`: read and validate a new `Subject` (synchronizing derived `gradeInfo.finalSum` and `gradeInfo.letterGrade`), append it at `subjects[numSubjects]`, and increment `numSubjects` by `1`.
  - **Edit Subject:**
    - If `numSubjects == 0`: stop immediately without prompting `targetClassCode` or `editChoice`.
    - If `targetClassCode` is not found: stop without prompting `editChoice`.
    - If found at `idx`: prompt `editChoice` in `[1; 7]` (if outside `[1; 7]`, display `"Error: not valid, please retry."` and re-prompt), validate and overwrite only the selected section(s) of `subjects[idx]`, leaving unselected fields intact. Whenever `gradeInfo` is updated, re-synchronize `finalSum` and `letterGrade` immediately.
  - **Delete Subject:**
    - If `numSubjects == 0`: stop immediately without prompting `targetClassCode` or `currentDate`.
    - If `targetClassCode` is not found: stop without prompting `currentDate`.
    - If found at `idx`: prompt and validate `currentDate` (if invalid, display `"Error, not valid, please retry."` and re-prompt), then compare chronologically with `subjects[idx].period.beginDate`:
      - If `currentDate >= beginDate` (today is on or after start date): reject deletion and keep `subjectList` unchanged.
      - If `currentDate < beginDate` (strictly before start date): remove `subjects[idx]`, shift subsequent subjects left to preserve order, and decrement `numSubjects` by `1`.
  - **Date comparison:** `currentDate < beginDate` holds iff (`currentDate.year < beginDate.year`) OR (`year` equal AND `currentDate.month < beginDate.month`) OR (`year` and `month` equal AND `currentDate.day < beginDate.day`).
- Edge cases:
  - Adding when list is full (`numSubjects == 10`):
    - Input: Attempt to add an 11th subject.
    - Expected Response: Display `"Cannot add subject: list is full (maximum 10 subjects)."` without prompting subject fields; existing 10 subjects remain unchanged.
  - Out-of-range `editChoice`:
    - Input: Matching subject found during Edit; user enters `editChoice = 0` or `8`.
    - Expected Response: Display `"Error: not valid, please retry."` and prompt re-entry for `editChoice`.
  - Editing grades (`editChoice = 6`) updates derived fields:
    - Input: Update grades from `[5.0, 5.0]` (`finalSum = 10.0`, `letterGrade = "D+"`) to `[9.0, 9.5]`.
    - Expected Response: `finalSum` (`18.5`) and `letterGrade` (`"A+"`) update immediately across all views; all unselected fields remain intact.
  - Deleting on, before, and after the start date:
    - Input: Subject has `beginDate = 01/09/2026`; `currentDate = 01/09/2026` (exact start), `02/09/2026` (after), vs. `31/08/2026` (before).
    - Expected Response: `01/09/2026` and `02/09/2026` reject with `"Cannot delete subject: subject has already started."`; `31/08/2026` deletes the subject and shifts remaining subjects left.
  - Deleting when target class code is not found (or invalid):
    - Input: `targetClassCode = "CS999"` (not found) or `"   "` (empty after trim).
    - Expected Response: `"CS999"` displays `"No subject found with class code: CS999."` without prompting `currentDate`; `"   "` displays `"Error: not valid, please retry."` and prompts re-entry.
  - Invalid `currentDate` during Delete:
    - Input: Matching subject found; user inputs `29/02/2026`, `31/04/2026`, or year `2025`.
    - Expected Response: Display `"Error, not valid, please retry."` and prompt re-entry for `currentDate`.
  - Deleting the only subject (`numSubjects == 1` -> `0`):
    - Input: 1 subject with `beginDate = 10/10/2026`, `currentDate = 01/10/2026`.
    - Expected Response: Subject is deleted (`numSubjects = 0`); subsequent views display `"No subjects available."`.
- Out of scope:
  - Interactive menu loop to repeatedly pick features and recording individual present/absent sessions
  - Enforcing unique `classCode` across all subjects or asking for deletion confirmation prompts.
  - Automatically reading the system clock date instead of user-inputted `currentDate`

### v0.19.0

#### 1. Requirements: RC013
- Tôi muốn xem danh sách đầy đủ thông tin của tất cả các môn, xem riêng từng học kỳ, và tính GPA theo học kỳ.

#### 2. Clarification
- Focus / Scope:
  - Provide three unified viewing and reporting capabilities built directly on `SubjectList` (`subjectList.subjects[10]` and `subjectList.numSubjects`) from RPM009:
    1. View a complete list containing full information of all recorded subjects.
    2. Filter and view full information of subjects belonging to a specific semester (`searchSemester`).
    3. Calculate and display the credit-weighted GPA for that same semester (`searchSemester`).
  - Prompt the user to enter `searchSemester` **once** and reuse that single input to output **both** the per-semester subject list (with total credits) and the semester GPA.
  - Standardize full-subject display through a single reusable `Subject` display function so both the all-subjects list and the per-semester list present complete, consistent details.
- Input:
  - Target semester (`searchSemester`) (guaranteed to be integer, range `> 0`), entered **once** and shared by both the per-semester subject list and the semester GPA calculation.
  - Input and display order:
    1. Display the complete list of all `subjectList.numSubjects` recorded subjects.
    2. Prompt and validate `searchSemester` once.
    3. Output both the matching subjects of `searchSemester` (with `totalCredits`) and the GPA of `searchSemester` using that single input (no second semester prompt).
  - Existing data reused unchanged from RPM009: `SubjectList subjectList` containing `subjects[10]` and `numSubjects` (integer, range `[1; 10]`).
  - All subject entry inputs and validation rules remain unchanged from RPM009.
- Output:
  - Full information list of all `subjectList.numSubjects` subjects: for each `subjectList.subjects[i]`, display all stored blocks consistently:
    - Identification & general info: `classCode`, `subjectName`, `credits`, `semester`.
    - Schedule & study period: all `schedule.numSessions` entries in `schedule.sessions[]` (using `weekdayNames` and `HH:MM - HH:MM`) and `period.beginDate` / `period.endDate` (`DD/MM/YYYY`).
    - Teacher info: `teacher.name`, `teacher.phone` (leading `'0'` preserved), `teacher.email`.
    - Attendance info: `attendance.totalSessions`, `attendance.absentSessions`, and derived non-attendance rate (real number, range `[0.00; 100.00]`, precision of 2 digits after the decimal point, unit `%`).
    - Grading info: recorded `gradeInfo.grades[0..gradeInfo.numTests - 1]` (precision of 1 digit), `gradeInfo.finalSum` (precision of 1 digit), subject average score (real number, range `[0.0; 10.0]`, precision of 1 digit), `gradeInfo.letterGrade`, and derived 4.0-scale grade point (real number, range `[0.0; 4.0]`, precision of 1 digit).
  - Per-semester report for the single inputted `searchSemester` (displayed in sequence):
    - Per-semester subject list:
      - If matching subjects exist: display full information (same format as above) for each matching `Subject` along with the semester's `totalCredits`.
      - If no subjects match: display `"No subjects found for this semester."`.
    - Semester GPA:
      - If matching subjects exist and `totalCredits > 0`: display semester GPA (real number, range `[0.00; 10.00]`, precision of 2 digits after the decimal point), e.g., `"Semester X GPA: Y.YY"`.
      - Otherwise display the corresponding notice message for sub-branches (`"No subjects found for this semester."` or `"Cannot calculate GPA (total credits is 0)."`).
- Business rules:
  - Single semester query flow: `searchSemester` is entered and validated once, then reused for both the per-semester subject list and the semester GPA calculation.
  - Full subject display: All-subjects view displays every element `subjectList.subjects[0]` through `subjectList.subjects[subjectList.numSubjects - 1]` via one shared display function taking a `Subject` struct.
  - Semester filtering (`subjectList.subjects[i].semester == searchSemester`):
    - Include all recorded subjects belonging to `searchSemester`, regardless of their `period.beginDate` or `period.endDate`.
    - Track `foundSubjects` and `totalCredits` across all `subjectList.numSubjects` subjects.
    - Determine display output via 2 mutually exclusive branches:
      - Main branch (`foundSubjects > 0`): Display complete information of every matching `subjectList.subjects[i]` and `totalCredits`.
      - Sub-branch (`foundSubjects == 0`): Display `"No subjects found for this semester."`.
  - Semester GPA calculation (10.0 scale, credit-weighted):
    - Initialize `foundSubjects = 0`, `totalCredits = 0`, and `weightedSum = 0.0`.
    - For each subject where `subjectList.subjects[i].semester == searchSemester`:
      - Compute the exact, unrounded subject average `exactAvg = subjectList.subjects[i].gradeInfo.finalSum / subjectList.subjects[i].gradeInfo.numTests` (without intermediate rounding).
      - Accumulate `foundSubjects = foundSubjects + 1`, `weightedSum = weightedSum + (exactAvg * subjectList.subjects[i].credits)`, and `totalCredits = totalCredits + subjectList.subjects[i].credits`.
    - Determine final GPA output via 3 mutually exclusive branches:
      - Main branch (`foundSubjects > 0` AND `totalCredits > 0`): Calculate `gpa = weightedSum / totalCredits` (floating-point division, rounded half up to 2 decimal places on display as `"Semester X GPA: Y.YY"`).
      - Sub-branch 1 (`foundSubjects == 0`): Do not compute GPA; display `"No subjects found for this semester."`.
      - Sub-branch 2 (`foundSubjects > 0` AND `totalCredits == 0`): Do not divide by zero; display `"Cannot calculate GPA (total credits is 0)."`.
  - Function modularization: Separate dedicated helper functions for displaying one `Subject`, displaying all subjects, displaying subjects by semester, and calculating/displaying semester GPA (passing `Subject` or `SubjectList`, and `searchSemester`).
- Edge cases:
  - Invalid target semester input:
    - Input: `searchSemester <= 0` (e.g., `searchSemester = 0`, `-2`).
    - Expected Response: Display `"Error: not valid, please retry."` and prompt re-entry (validated once before outputting both the semester's subjects and GPA).
  - No subjects found in `searchSemester` (`foundSubjects == 0`):
    - Input: Stored subjects belong only to semesters `1` and `2`; user enters `searchSemester = 5` once.
    - Expected Response: Without prompting for `searchSemester` a second time, per-semester view displays `"No subjects found for this semester."` and GPA calculation does not divide by zero and displays `"No subjects found for this semester."`.
  - Matching subjects exist but total credits equal 0 (`foundSubjects > 0` AND `totalCredits == 0`):
    - Input: Semester `2` has 2 subjects, both with `credits = 0`; user enters `searchSemester = 2` once.
    - Expected Response: Per-semester view displays full details of both subjects (`totalCredits = 0`); GPA calculation does not divide by zero and displays `"Cannot calculate GPA (total credits is 0)."`.
  - Multiple subjects with different credits in the same semester:
    - Input: Semester `1` has Subject A (`credits = 3`, exact avg `8.0`) and Subject B (`credits = 2`, exact avg `9.5`), plus Subject C in Semester `2`; user enters `searchSemester = 1` once.
    - Expected Response: All-subjects view displays all 3 subjects in full; then from the single `searchSemester = 1` input, the program displays only Subjects A and B (`totalCredits = 5`) followed immediately by `"Semester 1 GPA: 8.60"` (`(8.0 * 3 + 9.5 * 2) / 5`).
  - Unrounded intermediate average precision and half-up rounding in GPA:
    - Input: Semester `1` has 2 subjects with exact averages `8.333...` (`credits = 3`) and `8.333...` (`credits = 3`), or a semester whose exact GPA ends in `.xx5` (e.g., `4.125`).
    - Expected Response: Uses exact unrounded averages in `weightedSum` and applies round half up to 2 decimal places (`"Semester 1 GPA: 8.33"`, `4.125` -> `4.13`).
  - Boundary subject counts (`subjectList.numSubjects = 1` and `subjectList.numSubjects = 10` across multiple semesters):
    - Input: 1 subject total, or 10 subjects distributed across multiple semesters with uneven `schedule.numSessions` and `gradeInfo.numTests`.
    - Expected Response: All-subjects view prints every subject completely without accessing unused array slots; the single `searchSemester` query filters subjects and computes GPA using only matching subjects.
- Out of scope:
  - Filtering subjects by study status or comparing `period.beginDate` / `period.endDate` against the current date.
  - Interactive menu or CRUD operations (adding, editing, deleting subjects after entry).
  - Calculating semester GPA on the 4.0 scale or cumulative GPA (CGPA) across multiple semesters.

### v0.18.0

#### 1. Requirements: RPM009
- Toàn bộ thông tin của một môn, gồm tên môn, được gộp thành một khối duy nhất, thay vì rải rác ở nhiều nơi.

#### 2. Clarification
- Focus / Scope:
  - Refactor all per-subject attributes from RPM008 into a single unified `Subject` struct without leaving loosely related fields ungrouped inside it or across function parameters.
  - Group remaining tightly coupled field clusters into dedicated structs (`Schedule`, `Period`, `GradeInfo` nested inside `Subject`, and `SubjectList` wrapping `subjects[10]` with `numSubjects`) while reusing `Date`, `Session` (RPM007) and `Teacher`, `Attendance` (RPM008).
  - Replace all remaining per-subject parallel arrays from RPM008 (`classCodes[10][20]`, `subjectNames[10][100]`, `credits[10]`, `semesters[10]`, `d[10]`, `sessions[10][3]`, `beginDates[10]`, `endDates[10]`, `teachers[10]`, `attendances[10]`, `numTests[10]`, `grades[10][10]`, `finalSum[10]`, `finalAvg[10]`, and `letterGrades[10][3]`) with a single `SubjectList` struct (`subjects[10]` and `numSubjects`).
  - Keep the shared lookup array `weekdayNames` separate because it is program-wide constant data rather than per-subject data.
  - Preserve 100% of existing external behavior (prompts, validation rules, error messages, search results, and output formats) from RPM008.
- Input:
  - No new keyboard inputs; unchanged from RPM008.
  - Affected existing data (for `subjectList.numSubjects` subjects, integer, range `[1; 10]`):
    - Every per-subject field from RPM008 is now stored inside `subjectList.subjects[i]` (`0 <= i <= subjectList.numSubjects - 1`) via its basic fields and nested sub-structs instead of separate parallel arrays.
  - All existing input prompts, ranges, and validation rules remain unchanged from RPM008.
- Output:
  - Unchanged from RPM008 in format and content; all existing views (semester filter, gradebook, semester GPA, class code list, and search by class code) read fields directly from `subjectList` and its nested structs.
- Business rules:
  - Dedicated sub-structs inside `Subject`:
    - `Schedule`: groups `numSessions` (integer, range `[1; 3]`, replacing `d[i]`) and `sessions[3]` (`Session` array).
    - `Period`: groups `beginDate` and `endDate` (`Date` structs, constrained by `endDate > beginDate`).
    - `GradeInfo`: groups `numTests` (integer, range `[1; 10]`), `grades[10]` (real array, range `[0.0; 10.0]`), `finalSum` (real), and `letterGrade` (string, `"A+"` to `"F"`).
  - `GradeInfo` consistency & validity rule:
    - A `GradeInfo` block is valid if and only if `finalSum` matches the sum of `grades[0..numTests - 1]` and `letterGrade` matches the letter grade derived from the 1-decimal rounded average of `finalSum` and `numTests`.
    - Both `finalSum` and `letterGrade` are updated together via `syncGradeSummary` whenever `GradeInfo` is created (or updated in future extensions), and verified via `isGradeInfoValid` before reading derived values so stale results cannot be used.
  - `Subject` struct definition: groups basic info (`classCode`, `subjectName`, `credits`, `semester`) and 5 nested domain structs (`schedule`, `period`, `teacher`, `attendance`, `gradeInfo`).
  - `SubjectList` struct definition: groups `subjects[10]` (`Subject` array) and `numSubjects` (integer, range `[1; 10]`) so list-level functions do not pass `subjects[]` and `numSubjects` separately.
  - Function interface: domain functions accept or return `Schedule`, `Period`, `Teacher`, `Attendance`, `GradeInfo`, `Subject`, and `SubjectList` by value.
  - Derived values (non-attendance rate, per-subject average, 4.0-scale grade point, semester GPA) continue to be computed with the exact same formulas and decimal precisions as RPM008.
  - Regression invariance: all validation rules, trimming rules, prompts, error messages, and output layouts remain unchanged from RPM008.
- Edge cases:
  - Boundary subject counts (`numSubjects = 1` and `numSubjects = 10`):
    - Input: User enters 1 subject or the maximum 10 subjects.
    - Expected Response: All records are stored accurately in `subjectList.subjects[0..numSubjects - 1]` with no data overlap, behaving identically to RPM008.
  - Uneven nested array counts across subjects (`schedule.numSessions` and `gradeInfo.numTests`):
    - Input: `subjects[0]` has `schedule.numSessions = 1`, `gradeInfo.numTests = 2`; `subjects[1]` has `schedule.numSessions = 3`, `gradeInfo.numTests = 10`.
    - Expected Response: Each `Subject` reads, calculates, and displays only its own valid sessions and grades without accessing unused slots.
  - Nested string and struct preservation (trimming, leading `'0'`, zero total sessions):
    - Input: `subjectName = "  Data Structures  "`, `teacher.phone = "0987654321"`, `attendance.totalSessions = 0`.
    - Expected Response: Trimmed strings, leading `'0'` in phone, and `0.00%` non-attendance rate are stored and displayed identically to RPM008.
  - `GradeInfo` consistency check:
    - Input: Valid grades entered via `readGradeInfo` (e.g., 3 tests `8.0, 8.5, 9.0`).
    - Expected Response: `finalSum` (`25.5`) and `letterGrade` (`"A"`) are synchronized via `syncGradeSummary` and pass `isGradeInfoValid` across all views.
  - Regression check for class code search (`searchCode`):
    - Input: Valid `searchCode` (matching and non-matching, case-sensitive) after refactoring to `SubjectList`.
    - Expected Response: Compares against `subjectList.subjects[i].classCode` and displays the exact same found/not-found output as RPM008.
- Out of scope:
  - Adding new views, semester reporting changes, or GPA output changes (handled in RC013).
  - Adding an interactive menu or CRUD operations (adding, editing, deleting subjects or modifying grades after entry).
  - Using pointers to structs, dynamic memory allocation, or File I/O.

### v0.17.0

#### 1. Requirements: RPM008
- Thông tin giáo viên và thông tin chuyên cần được nhóm thành từng khối riêng.

#### 2. Clarification
- Focus / Scope:
  - Refactor teacher contact data and attendance data from RPM007 into two dedicated structs (`Teacher` and `Attendance`) so each domain is grouped into its own block.
  - Replace the separate parallel arrays (`teacher_names[10][51]`, `teacher_phones[10][11]`, `teacher_emails[10][101]`, `t[10]`, `a[10]`) with struct arrays (`teachers[10]` and `attendances[10]`).
  - All other data, features, and behaviors remain unchanged from RPM007.
- Input:
  - No new keyboard inputs; unchanged from RPM007.
  - Affected existing data (for `num_subjects` subjects):
    - Teacher fields (`name`, `phone`, `email`) are now stored in `Teacher teachers[10]` instead of 3 separate string arrays.
    - Attendance fields (`total_sessions`, `absent_sessions`) are now stored in `Attendance attendances[10]` instead of `t[10]` and `a[10]`.
  - All other existing inputs and arrays remain unchanged from RPM007.
- Output:
  - Unchanged from RPM007 in format and content; teacher details and attendance summary (including derived non-attendance rate `r`, precision of 2 digits after the decimal point, unit: `%`) are read directly from `teachers[i]` and `attendances[i]`.
- Business rules:
  - `Teacher` struct: groups `name`, `phone`, and `email` (strings) into one block; stored in `Teacher teachers[10]`.
  - `Attendance` struct: groups `total_sessions` and `absent_sessions` (integers) into one block; stored in `Attendance attendances[10]`.
  - Function interface: teacher and attendance functions pass and return `Teacher` / `Attendance` structs (or struct arrays) instead of passing individual fields separately.
  - Derived non-attendance rate: calculated directly from `Attendance` (`total_sessions`, `absent_sessions`) using the exact same formula as RPM007 (`0.00%` when `total_sessions == 0`).
  - All existing teacher/attendance validation rules, trimming rules, prompts, and error messages remain unchanged from RPM007.
- Edge cases:
  - Phone number starting with `'0'` stored in `Teacher`:
    - Input: `"0987654321"`.
    - Expected Response: Stored intact in `teachers[i].phone` and displayed identically to RPM007.
  - Zero total sessions stored in `Attendance` (division by zero prevention):
    - Input: `total_sessions = 0`, `absent_sessions = 0`.
    - Expected Response: Display non-attendance rate as `0.00%`, identical to RPM007.
  - Invalid teacher or attendance inputs:
    - Input: Invalid `name`/`phone`/`email`, or `absent_sessions > total_sessions`.
    - Expected Response: Trigger the exact same error messages and re-prompts as RPM007.
- Out of scope:
  - Updating attendance by marking an individual session as present or absent via a menu
  - Using pointers to structs, dynamic memory allocation, or File I/O

### v0.16.0

#### 1. Requirements: RPM007
- Thông tin ngày và thông tin buổi học được nhóm thành từng khối rõ ràng, để dễ đọc và dễ chuyển đi giữa các phần của chương trình.

#### 2. Clarification
- Focus / Scope:
  - Refactor calendar date data and study session schedule data from RC012 into two dedicated structs (`Date` and `Session`) so they are self-contained, readable, and easy to pass/return between functions.
  - Replace the encoded integer arrays (`begin_date[10]`, `end_date[10]`, `eT[10][3]`) with struct arrays (`begin_dates[10]`, `end_dates[10]`, `sessions[10][3]`).
  - All other data, features, and behaviors remain unchanged from RC012.
- Input:
  - No new keyboard inputs; unchanged from RC012.
  - Affected existing data (for `num_subjects` subjects):
    - Beginning and ending dates (`day`, `month`, `year`) are now stored as `Date` structs instead of encoded integers.
    - Study sessions (`weekday`, `start_hour`, `start_minute`, `end_hour`, `end_minute`) paired with `d[10]` are now stored as `Session` structs instead of encoded integers.
  - All other existing inputs and arrays remain unchanged from RC012.
- Output:
  - Unchanged from RC012 in format and content; dates (`DD/MM/YYYY`) and schedules (`<weekday> HH:MM - HH:MM`) are read directly from `begin_dates[i]`, `end_dates[i]`, and `sessions[i][j]` without decoding integers.
- Business rules:
  - `Date` struct: groups `day`, `month`, and `year` (integers) into one block; stored in `Date begin_dates[10]` and `Date end_dates[10]`.
  - `Session` struct: groups `weekday`, `start_hour`, `start_minute`, `end_hour`, and `end_minute` (integers) into one block; stored in `Session sessions[10][3]`.
  - Function interface: date and session functions pass and return `Date` / `Session` structs (or struct arrays) directly without integer encoding/decoding formulas.
  - Date comparison: chronological order (`begin_dates[i]` strictly earlier than `end_dates[i]`) is evaluated directly via the `year`, `month`, and `day` fields.
  - All existing validation ranges, prompts, and error messages remain unchanged from RC012.
- Edge cases:
  - Chronological comparison across `Date` fields:
    - Input: `begin_dates[i]` equal to or later than `end_dates[i]` (same year/month with `begin.day >= end.day`, or `begin.year > end.year`).
    - Expected Response: Rejected with the exact same error message and re-prompt behavior as RC012.
  - Leap-year boundary stored in `Date`:
    - Input: `29/02/2028` (valid) vs. `29/02/2026` (invalid).
    - Expected Response: Handled identically to RC012.
  - Boundary session count and weekday stored in `Session`:
    - Input: `d[i] = 1` or `d[i] = 3`; `weekday = 2` (`"Monday"`) and `weekday = 8` (`"Sunday"`); or `end_time <= start_time`.
    - Expected Response: Stored and displayed cleanly via `sessions[i][j]`, identical to RC012.
- Out of scope:
  - Grouping teacher and attendance data into structs
  - Merging all subject attributes into a single `Subject` struct.
  - Changing any existing validation rules, prompts, or outputs.

### v0.15.0

#### 1. Requirements: RC012
- Tôi muốn tìm một môn theo mã lớp, và xem danh sách mã lớp kèm tên môn. Tên các thứ trong tuần hiển thị thống nhất ở mọi nơi.

#### 2. Clarification
- Focus / Scope:
  - Display a summary list of all recorded subjects showing each subject's class code and subject name.
  - Search for a subject by its class code (`search_code`) and display its complete stored information if found.
  - Standardize weekday name display across the entire program using a single shared array of strings (`weekday_names`) instead of duplicated `if`/`switch` blocks.
- Input:
  - New keyboard input:
    - Target class code to search (`search_code`) (string, length range [1; 19] characters after trimming, must not be empty or whitespace-only).
  - Existing data reused from previous requirements (for `num_subjects` subjects, range [1; 10]):
    - `class_codes[10][20]` and `subject_names[10][100]` (from RC010).
    - `credits[10]`, `semesters[10]`, `d[10]`, `eT[10][3]`, `t[10]`, `a[10]`, `numTests[10]`, `grades[10][10]`, `finalSum[10]`, `begin_date[10]`, `end_date[10]` (from RC007–RC009).
    - `letter_grades[10][3]` (from RPM006).
    - `teacher_names[10][51]`, `teacher_phones[10][11]`, `teacher_emails[10][101]` (from RC011).
- Output:
  - Class code & subject name list for all `num_subjects` subjects, e.g., `"1. [IT101] - Introduction to Programming"`.
  - Search result for `search_code`:
    - If found: display all recorded details of the matching subject (class code, subject name, credits, semester, schedule with unified weekday names, attendance, grades/average/letter grade/4.0 scale, beginning/ending dates, and teacher information).
    - If not found: display `"No subject found with class code: <search_code>."`.
  - Unified weekday names (`"Monday"`, `"Tuesday"`, `"Wednesday"`, `"Thursday"`, `"Friday"`, `"Saturday"`, `"Sunday"`) displayed consistently in every schedule output across the program.
- Business rules:
  - Unified weekday mapping:
    - Store the 7 weekday names in a single shared array of strings `weekday_names` (`"Monday"`, `"Tuesday"`, `"Wednesday"`, `"Thursday"`, `"Friday"`, `"Saturday"`, `"Sunday"`).
    - For any valid weekday integer `w` in `[2; 8]`, always retrieve its display string via `weekday_names[w - 2]` inside a single shared helper function so all outputs (subject list, semester filter, search result) use the exact same format.
  - Listing class codes and subject names:
    - Traverse index `i` from `0` to `num_subjects - 1` and display `class_codes[i]` together with `subject_names[i]`.
  - Searching by class code:
    - Trim all leading and trailing spaces from `search_code` before validation and comparison (consistent with RC010 and RC011).
    - Validate length of the trimmed `search_code` within `[1; 19]` characters:
      - If empty (length `== 0`): display `"Error: Class code cannot be empty, please retry."` and prompt re-entry.
      - If length `> 19`: display `"Error: Class code cannot exceed 19 characters, please retry."` and prompt re-entry.
    - Initialize `found_count = 0` and traverse index `i` from `0` to `num_subjects - 1`, comparing `class_codes[i]` and the trimmed `search_code` using exact, case-sensitive string comparison (`strcmp(class_codes[i], search_code) == 0`).
    - Determine the final result based on 2 mutually exclusive branches:
      - Main branch (`found_count > 0`): Display full details for every matching subject.
      - Sub-branch (`found_count == 0`): Display `"No subject found with class code: <search_code>."`.
- Edge cases:
  - Empty or whitespace-only search input:
    - Input: `search_code = ""` or `"   "`.
    - Expected Response: After trimming, length is 0 -> Display `"Error: Class code cannot be empty, please retry."` and prompt re-entry.
  - Search input exceeding maximum length:
    - Input: Trimmed `search_code` has 20 or more characters (e.g., `"ABCDEFGHIJ1234567890"`).
    - Expected Response: Display `"Error: Class code cannot exceed 19 characters, please retry."` and prompt re-entry.
  - Boundary valid lengths:
    - Input: Trimmed `search_code` with length 1 (e.g., `"A"`) or length 19.
    - Expected Response: Accepted as valid input and searched normally.
  - Leading/trailing spaces in search input:
    - Input: Stored class code is `"IT101"`, user searches `"  IT101  "`.
    - Expected Response: Trim leading and trailing spaces to `"IT101"`, match the stored subject, and display its full details.
  - Class code not found (`found_count == 0`):
    - Input: `search_code = "CS999"` when no subject has that class code.
    - Expected Response: Display `"No subject found with class code: CS999."`.
  - Case sensitivity mismatch:
    - Input: Stored class code is `"IT101"`, user searches `"it101"`.
    - Expected Response: Treated as not matching (exact case-sensitive comparison) and displays `"No subject found with class code: it101."`.
  - Boundary weekday values:
    - Input: `w = 2` and `w = 8`.
    - Expected Response: Map to `weekday_names[0]` (`"Monday"`) and `weekday_names[6]` (`"Sunday"`).
- Out of scope:
  - Case-insensitive search or partial/substring matching (e.g., searching `"IT"` to match `"IT101"`).
  - Searching by subject name or teacher name.
  - Sorting the class code list alphabetically.
  - Using Structs (Stage 4), pointers (Stage 5–7), dynamic memory allocation (Stage 8), or File I/O (Stage 9).

### v0.14.0

#### 1. Requirements: RC011
- Tôi muốn nhập tên, số điện thoại và email của giáo viên. Số điện thoại giữ đủ các chữ số, kể cả số 0 ở đầu; email phải có dạng hợp lệ cơ bản.

#### 2. Clarification
- Focus / Scope:
  - Record and display each subject's teacher contact information: name, phone number, and email address.
  - Store teacher information using parallel 2D character arrays (arrays of strings) alongside existing subject arrays (`credits`, `semesters`, `class_codes`, `subject_names`, `letter_grades`, etc.) for `num_subjects` subjects (range [1; 10]).
  - Preserve all digits of the phone number, including leading zeros (`'0'`), by storing it as a string instead of an integer.
  - Trim leading and trailing spaces from all inputs and validate that the teacher name, phone number, and email follow valid formats.
- Input:
  - Existing data from previous requirements: Number of subjects (`num_subjects`, integer, range [1; 10]).
  - For each subject `i` (from `0` to `num_subjects - 1`), input 3 strings:
    - Teacher name (`teacher_names[i]`): string (max length 50 characters + 1 null terminator `'\0'`, may contain internal spaces, must not be empty after trimming).
    - Teacher phone number (`teacher_phones[i]`): string (exact length 10 digits + 1 null terminator `'\0'`, e.g., `"0912345678"`, digits `'0'`–`'9'` only, no internal spaces or special characters).
    - Teacher email (`teacher_emails[i]`): string (max length 100 characters + 1 null terminator `'\0'`, no internal spaces, basic valid email format).
- Output:
  - Display the teacher's name, phone number (with leading zeros intact), and email address alongside each subject's information, e.g., `"Teacher: Nguyen Van A | Phone: 0912345678 | Email: nva@school.edu.vn"`.
- Business rules:
  - Data mapping: Store the teacher's info of subject `i` at row `i` of parallel 2D char arrays `teacher_names[10][51]`, `teacher_phones[10][11]` (exact 10 digits + 1 null terminator `'\0'`), and `teacher_emails[10][101]`.
  - Input handling & trimming: Read each string into a temporary buffer, strip the trailing newline `'\n'`, and trim all leading and trailing spaces before validation and storage. Internal spaces are preserved in `teacher_names[i]`, but rejected in `teacher_phones[i]` and `teacher_emails[i]`.
  - Teacher name validation: After trimming, length must be between 1 and 50 characters.
  - Phone number validation:
    - Stored as a string (`char` array) so leading `'0'` digits are never dropped.
    - After trimming, length must be exactly 10 characters and every character must be a numeric digit (`'0'` to `'9'`), matching standard Vietnam phone format.
  - Basic email validation (after trimming):
    - Must not be empty, length must be <= 100 characters, and must not contain any whitespace characters.
    - Must contain **exactly one** `'@'` character.
    - Must have at least 1 character before `'@'` (local part).
    - Must have at least one `'.'` character after `'@'` (domain part), with at least 1 character between `'@'` and `'.'`, and at least 1 character after the last `'.'` (cannot start or end with `'.'`).
- Edge cases:
  - Leading/trailing spaces in valid input:
    - Input: `"  Nguyen Van A  "`, `" 0987654321 "`, `" nva@school.edu.vn "`
    - Expected Response: Trim leading and trailing spaces before validation, then store and display `"Nguyen Van A"`, `"0987654321"`, and `"nva@school.edu.vn"`.
  - Empty or whitespace-only teacher name:
    - Input: `""` or `"   "`
    - Expected Response: After trimming, length becomes 0 -> Display `"Error: Teacher name cannot be empty, please retry."` and prompt re-entry.
  - Phone number starting with `'0'`:
    - Input: `"0987654321"`
    - Expected Response: Accept and display `"0987654321"` (leading `'0'` is preserved).
  - Invalid phone number (contains letters/internal spaces or wrong length):
    - Input: `"09876abc21"`, `"0912 345678"`, or `"09123"`
    - Expected Response: Display `"Error: Invalid phone number, please retry."` and prompt re-entry.
  - Invalid email format (missing `'@'`, multiple `'@'`, missing `'.'` after `'@'`, internal spaces, or empty local/domain part):
    - Input: `"teacher.gmail.com"`, `"a@@b.com"`, `"a@b"`, `"@b.com"`, `"a @b.com"`, `"a@.com"`, `"a@b."`
    - Expected Response: Display `"Error: Invalid email format, please retry."` and prompt re-entry.
  - Input exceeds maximum length (after trimming):
    - Input: `teacher_names[i]` > 50 characters, `teacher_phones[i]` != 10 characters, or `teacher_emails[i]` > 100 characters.
    - Expected Response: Clear remaining characters in the input buffer if needed, display the corresponding error message, and prompt re-entry.
- Out of scope:
  - Grouping teacher information into a `Struct` (handled in Stage 4 / RPM008).
  - Supporting international phone formats (e.g., `"+84..."`) or dashes/spaces inside phone numbers.

### v0.13.0

#### 1. Requirements: RPM006
- Mục tiêu: điểm chữ (từ A+ đến F) được lưu đúng, và từ điểm chữ học viên có thể suy ra điểm hệ 4 tương ứng.

#### 2. Clarification
- Focus / Scope:
  - Derive and store each subject's letter grade (from `"A+"` to `"F"`) as a string in a 2D character array (`letter_grades`) parallel to existing subject arrays (`class_codes`, `subject_names`, `credits`, `semesters`, `finalSum`, `numTests`).
  - Derive each subject's corresponding 4.0-scale grade point (`gpa_4`) directly from its stored letter grade string.
- Input:
  - No new user inputs from the keyboard.
  - Existing data from previous requirements (for `num_subjects` subjects, range [1; 10]):
    - Array `finalSum` (1D array of real numbers, size 10) and `numTests` (1D array of integers, size 10, range [1; 10]) to obtain each subject's 10-scale average score (`avg_10`).
    - Existing string arrays from RC010: `class_codes[10][20]` and `subject_names[10][100]`.
- Output:
  - Stored array `letter_grades` (2D array of characters / array of strings, size `[10][3]`, max 2 characters such as `"A+"` + 1 null terminator `'\0'`).
  - For each subject `i`, display its stored letter grade (`letter_grades[i]`) and the derived 4.0-scale grade point (`gpa_4`, real number, range [0.0; 4.0], precision of 1 digit after the decimal point), e.g., `"Letter Grade: B+ | 4.0 Scale: 3.5"`.
- Business rules:
  - For each subject `i` from `0` to `num_subjects - 1`:
    - Calculate the 10-scale subject average `avg_10 = finalSum[i] / numTests[i]`, rounded to 1 decimal place using the round half up rule (consistent with the displayed per-subject average in RC007/RC008 so the letter grade matches the displayed score).
    - Convert `avg_10` to a letter grade string and store it into `letter_grades[i]`:
      - `9.0 <= avg_10 <= 10.0` -> `"A+"`
      - `8.5 <= avg_10 < 9.0` -> `"A"`
      - `8.0 <= avg_10 < 8.5` -> `"B+"`
      - `7.0 <= avg_10 < 8.0` -> `"B"`
      - `6.5 <= avg_10 < 7.0` -> `"C+"`
      - `5.5 <= avg_10 < 6.5` -> `"C"`
      - `5.0 <= avg_10 < 5.5` -> `"D+"`
      - `4.0 <= avg_10 < 5.0` -> `"D"`
      - `0.0 <= avg_10 < 4.0` -> `"F"`
    - Derive `gpa_4` by comparing the stored string `letter_grades[i]` (using `strcmp`), not directly from `avg_10`:
      - `"A+"` -> `4.0`
      - `"A"` -> `4.0`
      - `"B+"` -> `3.5`
      - `"B"` -> `3.0`
      - `"C+"` -> `2.5`
      - `"C"` -> `2.0`
      - `"D+"` -> `1.5`
      - `"D"` -> `1.0`
      - `"F"` -> `0.0`
- Edge cases:
  - 2-character letter grades (`"A+"`, `"B+"`, `"C+"`, `"D+"`):
    - Input: `avg_10 = 9.2` (maps to `"A+"`).
    - Expected Response: `letter_grades[i]` has size `3` (`char[3]`) to store `'A'`, `'+'`, and `'\0'` safely without buffer overflow; derived `gpa_4` is `4.0`.
  - Exact boundary scores (including rounded-up boundary):
    - Input: `avg_10 = 4.0` (or exact `3.95` rounded half up to `4.0`) -> Expected Response: Stored as `"D"`, derived `gpa_4 = 1.0`.
    - Input: `avg_10 = 3.9` -> Expected Response: Stored as `"F"`, derived `gpa_4 = 0.0`.
  - Unrecognized letter grade string (defensive check in the 4.0-scale lookup function):
    - Input: A string outside `{"A+", "A", "B+", "B", "C+", "C", "D+", "D", "F"}`.
    - Expected Response: Return `-1.0` to indicate an invalid letter grade instead of an undefined value.
- Out of scope:
  - Calculating semester GPA on the 4.0 scale (only per-subject letter grade and 4.0-scale grade point).
  - Manually inputting letter grades directly from the keyboard.
  - Using Structs (Stage 4) or dynamic memory allocation (Stage 8).

### v0.12.0

#### 1. Requirements: RC010
- Tôi muốn nhập mã lớp và tên môn. Tên môn có khoảng trắng vẫn được ghi đầy đủ; mã lớp và tên môn không được để trống.

#### 2. Clarification
- Focus / Scope:
  - Record and display the class code and full subject name for each subject using strings and 2D character arrays (arrays of strings).
  - Support subject names containing internal spaces, trim leading/trailing spaces, and ensure neither class code nor subject name is left empty.
  - Store the new string arrays in parallel with existing Stage 2 arrays (`credits`, `semesters`, `finalSum`, `numTests`) for `num_subjects` subjects, and display them alongside existing outputs in RC007 (subject list) and RC008 (grade table).
- Input:
  - Existing data from previous requirements: Number of subjects (`num_subjects`, integer, range [1; 10]).
  - Array `class_codes` (2D array of characters / array of strings, size `[10][20]`) storing each subject's class code (non-empty string, max 19 characters + 1 null terminator `'\0'`, guaranteed to contain no internal spaces, e.g., `"IT3011"`, `"152345"`).
  - Array `subject_names` (2D array of characters / array of strings, size `[10][100]`) storing each subject's full name, including internal spaces (non-empty string, max 99 characters + 1 null terminator `'\0'`).
- Output:
  - Display each recorded subject's class code (`class_codes[i]`) and full subject name (`subject_names[i]`) completely, e.g., `"Class Code: IT3011 | Subject Name: Data Structures"`.
  - When displaying the semester subject list (RC007) and the grade table/summary (RC008), include `class_codes[i]` and `subject_names[i]` for each subject alongside its credits, grades, sum, and average.
- Business rules:
  - Trimming rule: Leading and trailing whitespace characters (spaces/tabs) are trimmed from both `class_codes[i]` and `subject_names[i]` before validation and storage. Internal spaces within `subject_names[i]` are preserved.
  - Non-empty rule: After trimming, both `class_codes[i]` and `subject_names[i]` must have length >= 1.
  - Class code format rule: After trimming, `class_codes[i]` must not contain any space characters between its characters (matching standard university class code format).
  - Display integration rule: In both the subject list (RC007) and grade table (RC008), each subject `i` is identified and printed with its corresponding `class_codes[i]` and `subject_names[i]`.
- Edge cases:
  - Empty input (pressing Enter immediately):
    - Input: `class_codes[i] = ""` or `subject_names[i] = ""` (length == 0).
    - Expected Response: Display `"Error: not valid, please retry."` and ask to re-enter.
  - Whitespace-only input:
    - Input: `class_codes[i] = "   "` or `subject_names[i] = "   "`.
    - Expected Response: After trimming, length becomes 0 -> Display `"Error: not valid, please retry."` and ask to re-enter.
  - Leading/trailing spaces in valid input:
    - Input: `subject_names[i] = "   Data Structures   "` or `class_codes[i] = "  IT3011  "`.
    - Expected Response: Trim leading/trailing spaces and store `"Data Structures"` and `"IT3011"`.
  - Internal spaces in class code:
    - Input: `class_codes[i] = "IT 3011"`.
    - Expected Response: Display `"Error: not valid, please retry."` and ask to re-enter.
  - Input exceeds maximum length:
    - Input: `class_codes[i]` > 19 characters or `subject_names[i]` > 99 characters.
    - Expected Response: Clear remaining characters in the input buffer to prevent buffer overflow, display `"Error: not valid, please retry."`, and ask to re-enter.
- Out of scope:
  - Collapsing multiple consecutive internal spaces inside `subject_names[i]` into a single space.
  - Checking for duplicate class codes across subjects.
  - Searching or filtering subjects by class code (handled in RC012).
  - Storing letter grades / 4.0 scale (handled in RPM006) or teacher contact info (handled in RC011).
  - Using Structs (Stage 4) or dynamic memory allocation (Stage 8).

### v0.11.0

#### 1. Requirements: RC009
- Tôi muốn tính GPA của một học kỳ, trong đó mỗi môn được tính theo tín chỉ của chính môn đó.

#### 2. Clarification
- Focus / Scope:
  - Calculate and display the weighted GPA of a specific semester based on each subject's exact (unrounded) average grade and its corresponding credits.
  - Reuse the existing 1-dimensional parallel arrays (`credits`, `semesters`, `finalSum`, `numTests`) from RC007 and RC008.
- Input:
  - Target semester to calculate GPA (`search_s`) (guaranteed to be integer, range > 0).
  - Existing data from previous requirements (for `num_subjects` subjects, range [1; 10]):
    - Array `semesters` (1D array of integers, size 10, range > 0) storing the semester of each subject.
    - Array `credits` (1D array of integers, size 10, range [0; 20]) storing the credits of each subject.
    - Array `finalSum` (1D array of real numbers, size 10) storing the sum of recorded test grades of each subject.
    - Array `numTests` (1D array of integers, size 10, range [1; 10]) storing the number of tests of each subject.
- Output:
  - Display the semester's GPA (`gpa`) (real number, range [0.00; 10.00], rounded to 2 digits after the decimal point using round half up), e.g., `"Semester X GPA: Y.YY"`.
  - Or display the corresponding error/notice message for the sub-branches.
- Business rules:
  - Include all recorded subjects belonging to `search_s` in the GPA calculation, regardless of their beginning or ending dates.
  - Initialize `found_subjects = 0`, `total_credits = 0`, and `weighted_sum = 0`.
  - For each subject where `semesters[i] == search_s`:
    - `found_subjects = found_subjects + 1`
    - Compute the exact (unrounded) subject average `exact_avg = finalSum[i] / numTests[i]` and accumulate `weighted_sum = weighted_sum + (exact_avg * credits[i])` without intermediate rounding.
    - `total_credits = total_credits + credits[i]`
  - Determine the final result based on 3 mutually exclusive branches:
    - Main branch (`found_subjects > 0` AND `total_credits > 0`): Calculate `gpa = weighted_sum / total_credits`, round to 2 decimal places using the round half up rule (e.g., `4.125` rounds to `4.13`, `4.425` rounds to `4.43`), and display `"Semester X GPA: Y.YY"`.
    - Sub-branch 1 (`found_subjects == 0`): No subjects belong to `search_s`; do not compute GPA, display `"No subjects found for this semester."`.
    - Sub-branch 2 (`found_subjects > 0` AND `total_credits == 0`): Subjects exist in `search_s` but their total credits equal 0; do not divide by zero, display `"Cannot calculate GPA (total credits is 0)."`.
- Edge cases:
  - Invalid semester input:
    - Input: `search_s <= 0` (e.g., `search_s = 0, -2`)
    - Expected Response: Display `"Error: not valid, please retry."` and ask to re-enter.
  - No subjects found in the semester (Sub-branch 1):
    - Input: `search_s` does not match any element in `semesters` (`found_subjects == 0`).
    - Expected Response: Display `"No subjects found for this semester."` and do not compute GPA.
  - Total credits equal to 0 (Sub-branch 2):
    - Input: At least 1 subject matches `search_s` (`found_subjects > 0`), but all matching subjects have `credits[i] == 0` (`total_credits == 0`).
    - Expected Response: Display `"Cannot calculate GPA (total credits is 0)."` instead of dividing by zero.
  - Halfway GPA value (`x.xx5`):
    - Input: 1 subject with 3 credits and 4 test grades `4.0, 4.0, 4.0, 4.5` (exact GPA `4.125`).
    - Expected Response: Round half up and display `"Semester 1 GPA: 4.13"`.
- Out of scope:
  - Converting GPA to letter grades (A+ to F) or the 4.0 grading scale (handled in Stage 3 / RPM006).
  - Calculating cumulative GPA (CGPA) across multiple semesters.
  - Using Structs or string arrays to store subject names.
  - Filtering out upcoming/future subjects based on their beginning date (`begin_date`) or comparing against the current date.

### v0.10.0

#### 1. Requirements: RC008
- Tôi muốn xem bảng điểm nhiều môn, mỗi môn có số bài kiểm tra riêng, và xem được điểm trung bình của từng môn.

#### 2. Clarification
- Focus / Scope:
  - Extend RC007 by adding a dedicated multi-subject gradebook view for ALL recorded subjects (not filtered by semester).
  - Display each subject's independent list of test grades (based on its own `num_tests[i]`) alongside its average score (`avg[i]`).
- Input:
  - No new inputs (reuses `n`, `num_tests[i]`, and `grades[i][j]` unchanged from RC007).
  - Clarification on existing decimal input: each test grade `grades[i][j]` is a real number in range [0.0; 10.0] with a precision of 1 digit after the decimal point (e.g., `8.5`).
- Output:
  - Display the gradebook for all `n` subjects (from Subject 1 to Subject `n`). For each subject `i`:
    - Recorded test grades: `grades[i][0]` to `grades[i][num_tests[i] - 1]` (real numbers, range [0.0; 10.0], precision of 1 digit after decimal point, e.g., `7.0, 8.5`).
    - Average score `avg[i]` (real number, range [0.0; 10.0], precision of 1 digit after decimal point, e.g., `7.8`).
- Business rules:
  - Uneven row mapping: For each subject `i` (`0 <= i <= n - 1`), only columns `0` through `num_tests[i] - 1` in row `i` of `grades` are valid. Unused columns (`j >= num_tests[i]`) are excluded from display and calculation.
  - Average score formula: `avg[i] = (grades[i][0] + grades[i][1] + ... + grades[i][num_tests[i] - 1]) / num_tests[i]`, rounded to 1 decimal place when displayed.
- Edge cases:
  - Uneven number of tests across subjects:
    - Input: Subject 1 has `num_tests[0] = 2`, Subject 2 has `num_tests[1] = 5`.
    - Expected Response: Subject 1 displays and averages only its 2 grades; Subject 2 displays and averages its 5 grades without reading uninitialized elements.
  - Repeating decimal average:
    - Input: Subject 1 has 3 grades `8.0, 8.0, 9.0` (exact average `8.333...`).
    - Expected Response: Display `avg[0]` rounded to 1 decimal place (`8.3`).
- Out of scope:
  - Filtering the gradebook by semester (already handled in RC007).
  - Calculating credit-weighted semester GPA (handled in RC009).
  - Weighted test grades, sorting, editing, or deleting recorded grades.

### v0.9.0

#### 1. Requirements: RC007
- Tôi muốn quản lý nhiều môn cùng lúc. Với mỗi môn, chương trình lưu tín chỉ và học kỳ; tôi xem được tổng tín chỉ và danh sách môn theo từng học kỳ.

#### 2. Clarification
- Focus / Scope:
  - Upgrade the program from managing a single subject to managing multiple subjects simultaneously using parallel 1D and 2D arrays.
  - Retain all previously implemented information for each subject (credits, semester, schedule, attendance, test grades, and beginning/ending dates) using a subject-by-subject input flow.
  - Add the ability to filter and display the list of subjects, along with the total credits, for a specific semester.
- Input:
  - Number of subjects (`n`) (guaranteed to be integer, range [1; 10]).
  - For each subject `i` (from `0` to `n - 1`), store all existing attributes:
    - Credits (`credits[i]`, integer, range [0; 20]).
    - Semester (`semesters[i]`, integer, range > 0).
    - Schedule: number of studying days (`d[i]`, integer, range [1; 3]) and encoded sessions (`eT[i][3]` storing weekday [2; 8], start/end time).
    - Attendance: total sessions (`t[i]`, integer, range [0; 30]) and absent sessions (`a[i]`, integer, range [0; 30]).
    - Test grades: number of tests (`num_tests[i]`, integer, range [1; 10]) and individual grades (`grades[i][10]`, real, range [0.0; 10.0]).
    - Duration: beginning date (`begin_date[i]`) and ending date (`end_date[i]`, valid calendar dates in range [2026; 2032]).
  - A specific semester to search/view (`search_s`, integer, range > 0).
  - Input order:
    1. Input the total number of subjects (`n`).
    2. For each subject `i` from `0` to `n - 1` (subject-by-subject): input all attributes of subject `i` in the established order (credits -> semester -> schedule -> attendance -> test grades -> beginning/ending dates) before moving to subject `i + 1`.
    3. After all subjects are recorded, input the target semester (`search_s`) to filter.
- Output:
  - Display the list of recorded subjects (along with their stored information) that belong to the inputted semester (`search_s`).
  - Display the Total Credits calculated from the subjects in that specific semester.
- Business rules:
  - Data mapping: Each subject `i` (`0 <= i <= n - 1`) is associated with its corresponding attributes at index `i` across all parallel arrays (`credits[i]`, `semesters[i]`, `eT[i]`, `t[i]`, `a[i]`, `grades[i]`, `begin_date[i]`, `end_date[i]`).
  - Existing per-subject rules: All validation and calculation rules from previous requirements (end time > start time, `t >= a`, non-attendance rate `r`, grade `sum`/`avg`, valid calendar dates with `begin_date < end_date`) remain unchanged for each subject `i`.
  - Grade precision rule: Each valid test grade is rounded to 1 decimal place (round half up) before being stored in `grades[i][j]`. Both `sum` and `avg` are calculated directly from these stored values so that the displayed sum always matches the sum of the displayed grades.
  - Average rounding rule: `avg` is rounded to 1 decimal place using the round half up rule (e.g., `8.25` rounds to `8.3`).
  - Filtering condition: A subject `i` is included in the result if and only if `semesters[i] == search_s`.
  - Total credits formula: `total_credits = sum of all credits[i]` where `semesters[i] == search_s` (equals `0` if no subjects match).
- Edge cases:
  - Array bounds: Ensure the number of subjects strictly respects the array size limit (`n <= 10`) to prevent buffer overflow.
  - No subjects found: If no elements in `semesters` match `search_s`, display an appropriate message (e.g., "No subjects found for this semester") and `total_credits = 0`.
  - Grade with more than 1 decimal place: e.g., `8.04` and `8.04` are rounded to `8.0` and `8.0` when stored, resulting in `Sum: 16.0` and `Avg: 8.0`.
  - Halfway average value: e.g., `8.0` and `8.5` (exact average `8.25`) rounds half up to `Avg: 8.3`.
- Out of scope:
  - Using string arrays for actual subject names or class codes (handling by index/ID like Subject 1, Subject 2 is sufficient).
  - Using Structs to group subject data (keeping it to parallel arrays).


### v0.8.0

#### 1. Requirements: RPM005
- Lịch học của môn được lưu, nhập và hiển thị đúng theo số buổi thực tế của môn đó.

#### 2. Clarification
- Focus / Scope:
  - Store the subject's encoded schedule (weekday, start time, end time) into a 1-dimensional array (`eT`) instead of using separate individual variables (`eT_1`, `eT_2`, `eT_3`).
  - Accurately input, record, and display the schedule dynamically based on the actual number of studying days (`d`).
- Input:
  - Number of studying days (`d`) (guaranteed to be integer, range [1; 3]).
  - For each session: Weekday (`w`, integer, range [2; 8]), Start time (`h1` [0; 23], `m1` [0; 59]), and End time (`h2` [0; 23], `m2` [0; 59]).
    - Stored as an encoded integer inside a 1D array `eT` (size 3).
- Output:
  - Display the formatted schedule for all `d` sessions decoded from the `eT` array, separated by `", "`.
- Business rules:
  - Encode each valid session's schedule into a single integer (`w * 100000000 + h1 * 1000000 + m1 * 10000 + h2 * 100 + m2`) and store it into `eT[i]` (with `i` from 0 to `d - 1`).
  - End time must be strictly after Start time for each session (`h2 * 60 + m2 > h1 * 60 + m1`).
- Edge cases:
  - Array bounds: Ensure the number of stored and displayed sessions strictly respects the array size limit (`d <= 3`) to prevent buffer overflow.
- Out of scope:
  - Sorting the schedule array chronologically by weekday.
  - 2D array implementation (handling multiple subjects' schedule arrays simultaneously).

### v0.7.0

#### 1. Requirements: RPM004
- Điểm của từng bài kiểm tra được lưu đủ, đúng theo số bài của từng môn; tổng điểm và trung bình được tính đúng với số bài đó.

#### 2. Clarification
- Focus / Scope:
  - Store all individual test grades into a 1-dimensional array instead of accumulating them directly.
  - Calculate the total and average scores accurately based on the stored elements in the array.
- Input:
  - Number of tests (n) (guaranteed to be integer, range [1; 10])
  - Test grade (g) (guaranteed to be real, range [0.0; 10.0], precision of 1 digit)
  - Array `grades` (1D array of real numbers, size 10) to store the valid inputted test grades.
- Output:
  - Display the list of recorded grades directly from the `grades` array.
  - Display Sum (sum) and Average (avg) calculated from the array.
- Business rules:
  - Store each valid grade `g` into `grades[i]` (with `i` from 0 to n-1).
  - Use a loop to traverse the `grades` array to calculate `sum = grades[0] + ... + grades[n-1]`.
  - avg = sum / n.
- Edge cases:
  - Array bounds: Ensure the input loop strictly respects the array size limit (n <= 10) to prevent buffer overflow.
- Out of scope:
  - Sorting, modifying, or deleting the grades after they are stored.
  - 2D array implementation (handling multiple subjects' grades arrays simultaneously).
  
### v0.6.0

#### 1. Requirements: RC006
- Tôi muốn ghi nhận ngày bắt đầu và ngày kết thúc của môn học. Chương trình chỉ chấp nhận ngày có thật, và ngày kết thúc không được trước ngày bắt đầu.

#### 2. Clarification
- Focus / Scope:
  - Record the beginning date and last date of the subject  
  - Fully demonstrate: DD/MM/YYYY
- Input:
  - Beginning Date (d_1) (guaranteed to be integer, range [1; 31])
  - Beginning Month(m_1) (guaranteed to be integer, range [1; 12])
  - Beginning Year(y_1) (guaranteed to be integer, range [2026; 2032])
  - Ending Date (d_2) (guaranteed to be integer, range [1; 31])
  - Ending Month(m_2) (guaranteed to be integer, range [1; 12])
  - Ending Year(y_2) (guaranteed to be integer, range [2026; 2032])
- Output:
  - Display Beginning time in format of DD/MM/YYYY.
  - Display Ending time in format of DD/MM/YYYY.
- Business rules:
  - d = [1; 31] for January & March & May & July & August & October & December
  - d = [1; 30] for the remaining 6 months except the 6 above and February
  - d = [1; 29] for February in Leap year
  - d = [1; 28] for February in Non - leap year
  - Beginning time < Ending time
- Edge cases:
  - Date exceed the limit:
    - Input: 1 > d or d > 31 (e.g: d = 34, 38, etc)
    - Expected Response: Display "Error, not valid, please retry." and ask to re-enter.
  - Month exceed the limit:
    - Input: 1 > m or m > 12 (e.g: m = 14, 28, etc)
    - Expected Response: Display "Error, not valid, please retry." and ask to re-enter.
  - Year exceed the limit:
    - Input: 2026 > y or y > 2032 (e.g: y = 1999, 2007, 2048, etc)
    - Expected Response: Display "Error, not valid, please retry." and ask to re-enter.
- Out of scope:
  - Total of studying days in the period
  - None

### v0.5.0

#### 1. Requirements: RPM003
- Các phép tính chuyên cần, phép tính điểm môn học và kiểm tra điều kiện giờ học được tách riêng, để dùng lại được cho nhiều môn.

#### 2. Clarification
- None

### v0.4.0

#### 1. Requirements: RPM002
- Mọi ô nhập liệu trong chương trình hoạt động theo cùng một cách, không phải viết lại cùng một đoạn kiểm tra ở nhiều nơi.

#### 2. Clarification
- None

### v0.3.0

#### 1. Requirements: RC005
- Tôi muốn ghi nhận điểm kiểm tra của môn (số bài kiểm tra tùy theo từng môn), và xem từng điểm, tổng điểm, điểm trung bình.

#### 2. Clarification
- Focus / Scope: Record test scores, sum, and calculate average grade for a subject. 
- Input: 
    - Number of tests (n) (guaranteed to be integer, range [0; 10]) 
    - Test grade (g) (guaranteed to be number, range [0.0, 10.0], precision of 1 digits after decimal points) 
- Output:
    - Sum of all grades' points (sum) (real, range [0.0; 100.0], precision of 1 digits after decimal points)
    - Average of all grades' points (avg) (real, range [0.0; 10.0], precision of 1 digits after decimal points)
- Business rules: 
    - Formula: 
        - sum = g1 + g2+ g3 + g4 + g5 + ..... + gn
        - avg = sum / n
- Edge cases: 
    - Input: Grade g < 0.0 or g > 10.0 (e.g: 11.5 or -2.0) or n < 0 
    - Expected Response: Display ""Error: Entry must be between 0.0 and 10.0."" and prompt re-entry for that test. 
- Out of scope: Weighted grade calculations (e.g., midterm/final weight percentages).

### v0.2.0 

#### 1. Requirements: RC003
- Tôi muốn theo dõi chuyên cần: nhập số buổi có mặt và số buổi vắng, và xem tỷ lệ chuyên cần của môn.

#### 2. Clarification
- Focus / Scope: Track the number of total and absent sessions for a subject and display
- Input:
    - Total Sessions (guaranteed to be integer, range [0; 30])
    - Absent Sessions (guaranteed to be integer, range [0; 30])
- Output: 
    - Percentage of Non-attendance rate (r) (real, range [0; 100], precision of 2 digits after decimal points, unit: %); display format: "Non - Attendance Rate: XX.XX%" (e.g., 90.00%).
- Business rules:
    - Total sessions >= absent sessions
    - Formula: r = (a / t )* 100.0 
- Explicit float casting is mandatory to prevent integer division precision loss. 
- Edge cases: 
    - Input: t < 0 or t - a < 0 (Total - Absent < 0) or negative numbers (e.g., t = -2). 
    - Expected Response: Display "Error: Not valid, retry." and prompt user to re-enter.
- Out of scope: Automatic exam disqualification warning (in case of absent sessions(a) is exceed the limit of maxmimum absent sessions required by the teacher)

### v0.1.0

#### 1. Requirements: RC002
- Tôi muốn ghi nhận học kỳ và lịch học của môn. Một môn có thể học nhiều buổi trong tuần, mỗi buổi có giờ bắt đầu và giờ kết thúc, và giờ kết thúc phải sau giờ bắt đầu. Lịch hiển thị rõ ràng, dễ đọc.

#### 2. Clarification
- Focus / Scope: Record semester, weekday, start time, and end time.  
- Input:
    - Semester (guaranteed to be integer, range (0; +inf))
    - Number of studying days per week ( guaranteed to be integer, range [1; 3])
    - For each study days per week include:
        -  Weekday (guaranteed to be integer, range [2; 8]) (2 = Monday, 3 = Tuesday, ..., 8 = Sunday)
        -  Start time / End time: 
            - Hour (guaranteed to be integer , range [0; 23])
            - Minute (guaranteed to be integer, range [0; 59])
- Business rules: End time > Start time. 
- Output: Display timetable in formatted 24-hour string (HH:MM). 
- Edge cases:
    - Input: End time <= Start time (e.g., Start 10:00, End 09:00). 
    - Expected Response: Display "Error: not valid, please retry." and ask to re-enter. 
- Out of scope: Dynamic conflict checking with other subjects.

### v0.0.1

#### 1. Requirements: RPM001
- Mục tiêu: khi nhập sai kiểu (ví dụ gõ chữ thay vì số), chương trình báo lỗi và yêu cầu nhập lại, không bị kẹt hay lặp mãi.

#### 2. Clarification
- Focus / Scope: Handle non-numeric / invalid input types. 
- Constraints: Input must be a valid integer. 
- Input: Credits (guaranteed to be integer, range [0; 20])(the program will automatically handle with the character the user input)
- Business rules: Clear buffer when input stream fails(Input: String or char (e.g., "abc") )
-  Edge cases:
    - Input: String or char (e.g., "abc"). 
    - Expected Response: Display "Credits only from 0 to 20, please retry" and prompt user to re-enter. 
- Out of scope: Dynamic memory allocation for input buffer.

### v0.0.0

#### 1. Requirements
- Manage only a single subject
- Manage single subject's credits
#### 2. Clarification
- No need to display any other subject's info(Focus solely on 1)
- Input: Credits (integer, range [0; 20])
- Add new credits
- Display the credits of that subject
- Out of scope:
    - No name of the subjects
    - Remove the credits
    - Update the credits
#### 3. Idea & Design
- UI: console
- UI flow: 
    - Prompt user: Insert numbers of credits
    - After insert, display numbers of credits
#### 4. Implementation
- [main.c](main.c)
#### 5. Testing 
| Scenario | Input | Output |
| :--- | :--- | :--- |
| 1 | 0 | 0 |
| 2 | 20 | 20 |
| 3 | 12 | 12 |

#### 6. Review
