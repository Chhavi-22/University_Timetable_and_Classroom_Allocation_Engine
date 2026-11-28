#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COURSES 100
#define MAX_ROOMS 50
#define MAX_ALLOCATIONS 200
#define MAX_SLOTS 8

// ==========================================
// 1. DATA STRUCTURES
// ==========================================

// Stores course information
typedef struct {
    int id;
    char name[50];
    char faculty[50];
    int students;
    int duration;
} Course;

// Stores classroom information
typedef struct {
    int id;
    char name[50];
    int capacity;
} Classroom;

// Stores timetable allocation information
typedef struct {
    int courseIndex;
    int roomIndex;
    int startSlot;
} Allocation;

// Stores activity information for Activity Selection
typedef struct {
    char name[50];
    int start;
    int end;
} Activity;

// ==========================================
// 2. GLOBAL ARRAYS AND COUNTERS
// ==========================================

Course courses[MAX_COURSES];
Classroom rooms[MAX_ROOMS];
Allocation allocations[MAX_ALLOCATIONS];

int courseCount = 0;
int roomCount = 0;
int allocationCount = 0;
int benchmarkMode = 0;

// ==========================================
// 3. INPUT VALIDATION
// ==========================================

int readInteger(char message[]) {
    int value;
    int result;

    while (1) {
        printf("%s", message);
        result = scanf("%d", &value);

        if (result == 1) {
            return value;
        }

        printf("Invalid input! Please enter a number.\n");

        while (getchar() != '\n');
    }
}

// ==========================================
// 4. LINEAR SEARCH
// ==========================================

// Search for a course using its ID
int findCourse(int id) {
    int i;

    for (i = 0; i < courseCount; i++) {
        if (courses[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Search for a classroom using its ID
int findClassroom(int id) {
    int i;

    for (i = 0; i < roomCount; i++) {
        if (rooms[i].id == id) {
            return i;
        }
    }

    return -1;
}

// ==========================================
// 5. COURSE MANAGEMENT
// ==========================================

void addCourse() {
    int id;

    if (courseCount >= MAX_COURSES) {
        printf("Course limit reached!\n");
        return;
    }

    id = readInteger("Enter course ID: ");

    if (id <= 0 || findCourse(id) != -1) {
        printf("Invalid or duplicate course ID!\n");
        return;
    }

    courses[courseCount].id = id;

    printf("Enter course name (no spaces): ");
    scanf("%49s", courses[courseCount].name);

    printf("Enter faculty name (no spaces): ");
    scanf("%49s", courses[courseCount].faculty);

    courses[courseCount].students =
        readInteger("Enter number of students: ");

    courses[courseCount].duration =
        readInteger("Enter duration in slots: ");

    if (courses[courseCount].students <= 0 ||
        courses[courseCount].duration <= 0 ||
        courses[courseCount].duration > MAX_SLOTS) {

        printf("Invalid student count or duration!\n");
        return;
    }

    courseCount++;

    printf("Course added successfully!\n");
}

// ==========================================
// 6. CLASSROOM MANAGEMENT
// ==========================================

void addClassroom() {
    int id;

    if (roomCount >= MAX_ROOMS) {
        printf("Classroom limit reached!\n");
        return;
    }

    id = readInteger("Enter classroom ID: ");

    if (id <= 0 || findClassroom(id) != -1) {
        printf("Invalid or duplicate classroom ID!\n");
        return;
    }

    rooms[roomCount].id = id;

    printf("Enter classroom name (no spaces): ");
    scanf("%49s", rooms[roomCount].name);

    rooms[roomCount].capacity =
        readInteger("Enter classroom capacity: ");

    if (rooms[roomCount].capacity <= 0) {
        printf("Invalid classroom capacity!\n");
        return;
    }

    roomCount++;

    printf("Classroom added successfully!\n");
}

// ==========================================
// 7. DISPLAY COURSES
// ==========================================

void displayCourses() {
    int i;

    printf("\n========== COURSE DETAILS ==========\n");

    if (courseCount == 0) {
        printf("No courses available.\n");
        return;
    }

    for (i = 0; i < courseCount; i++) {
        printf("\nID: %d", courses[i].id);
        printf("\nName: %s", courses[i].name);
        printf("\nFaculty: %s", courses[i].faculty);
        printf("\nStudents: %d", courses[i].students);
        printf("\nDuration: %d slots\n", courses[i].duration);
    }
}

// ==========================================
// 8. DISPLAY CLASSROOMS
// ==========================================

void displayClassrooms() {
    int i;

    printf("\n========== CLASSROOM DETAILS ==========\n");

    if (roomCount == 0) {
        printf("No classrooms available.\n");
        return;
    }

    for (i = 0; i < roomCount; i++) {
        printf("\nID: %d", rooms[i].id);
        printf("\nName: %s", rooms[i].name);
        printf("\nCapacity: %d\n", rooms[i].capacity);
    }
}

// ==========================================
// 9. SELECTION SORT
// ==========================================

// Selection Sort for a copied course array
void selectionSort(Course arr[], int n) {

    int i, j, maxIndex;
    Course temp;

    for (i = 0; i < n - 1; i++) {

        maxIndex = i;

        for (j = i + 1; j < n; j++) {

            if (arr[j].duration > arr[maxIndex].duration) {
                maxIndex = j;
            }
        }

        if (maxIndex != i) {
            temp = arr[i];
            arr[i] = arr[maxIndex];
            arr[maxIndex] = temp;
        }
    }
}

// ==========================================
// MERGE SORT
// ==========================================

void merge(Course arr[], int left, int mid, int right) {

    Course temp[MAX_COURSES];

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {

        if (arr[i].duration >= arr[j].duration) {
            temp[k++] = arr[i++];
        }
        else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}

void mergeSort(Course arr[], int left, int right) {

    if (left < right) {

        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

// ==========================================
// QUICK SORT
// ==========================================

// Partition the array using the last element as pivot
int partition(Course arr[], int low, int high) {

    int pivot = arr[high].duration;
    int i = low - 1;
    Course temp;

    for (int j = low; j < high; j++) {

        if (arr[j].duration >= pivot) {

            i++;

            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

// Quick Sort in descending order
void quickSort(Course arr[], int low, int high) {

    if (low < high) {

        int pivotIndex = partition(arr, low, high);

        quickSort(arr, low, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, high);
    }
}

// ==========================================
// CHECK SORTING CORRECTNESS
// ==========================================

int isSorted(Course arr[], int n) {

    for (int i = 0; i < n - 1; i++) {

        if (arr[i].duration < arr[i + 1].duration) {
            return 0;
        }
    }

    return 1;
}

void generateBenchmarkData(Course arr[], int n, int type) {

    for (int i = 0; i < n; i++) {

        arr[i] = (Course){0};
        arr[i].id = i + 1;

        if (type == 0) {
            // Varied course durations
            arr[i].duration = (i * 7 + 3) % 10 + 1;
        }

        else if (type == 1) {
            // Reverse-sorted input
            arr[i].duration = i + 1;
        }
    }
}

// ==========================================
// SORT COURSES BY ID
// ==========================================

void sortCoursesByID(Course arr[], int n) {

    int i, j;
    Course temp;

    for (i = 0; i < n - 1; i++) {

        for (j = 0; j < n - i - 1; j++) {

            if (arr[j].id > arr[j + 1].id) {

                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// ==========================================
// ITERATIVE BINARY SEARCH
// ==========================================

int iterativeBinarySearch(Course arr[], int n, int key) {

    int low = 0;
    int high = n - 1;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        if (arr[mid].id == key) {
            return mid;
        }

        else if (arr[mid].id < key) {
            low = mid + 1;
        }

        else {
            high = mid - 1;
        }
    }

    return -1;
}

// ==========================================
// RECURSIVE BINARY SEARCH
// ==========================================

int recursiveBinarySearch(Course arr[], int low, int high, int key) {

    if (low > high) {
        return -1;
    }

    int mid = low + (high - low) / 2;

    if (arr[mid].id == key) {
        return mid;
    }

    else if (arr[mid].id < key) {
        return recursiveBinarySearch(arr, mid + 1, high, key);
    }

    else {
        return recursiveBinarySearch(arr, low, mid - 1, key);
    }
}

// ==========================================
// 10. OVERLAP DETECTION
// ==========================================

// Check whether two time intervals overlap
int hasOverlap(int start1, int duration1,
               int start2, int duration2) {

    return start1 < start2 + duration2 &&
           start2 < start1 + duration1;
}




// ==========================================
// 11. CONFLICT DETECTION
// ==========================================

int isAvailable(int courseIndex,
                int roomIndex,
                int startSlot) {

    int i;

    for (i = 0; i < allocationCount; i++) {

        int oldCourse = allocations[i].courseIndex;

        if (hasOverlap(
                startSlot,
                courses[courseIndex].duration,
                allocations[i].startSlot,
                courses[oldCourse].duration)) {

            // Check classroom clash
            if (allocations[i].roomIndex == roomIndex) {
                return 0;
            }

            // Check faculty clash
            if (strcmp(
                    courses[oldCourse].faculty,
                    courses[courseIndex].faculty) == 0) {

                return 0;
            }
        }
    }

    return 1;
}

// ==========================================
// 12. GREEDY TIMETABLE GENERATION
// ==========================================

void generateTimetable() {
    int i, slot, room;
    int found;

    if (courseCount == 0 || roomCount == 0) {
        printf("Add courses and classrooms first!\n");
        return;
    }

    // Clear previous timetable
    allocationCount = 0;

    // Sort courses by decreasing duration
    selectionSort(courses, courseCount);

    if (!benchmarkMode) {
        printf("\nGenerating timetable...\n");
    }

    for (i = 0; i < courseCount; i++) {

        found = 0;

        // Try each possible starting slot
        for (slot = 1;
             slot <= MAX_SLOTS - courses[i].duration + 1
             && !found;
             slot++) {

            // Try each classroom
            for (room = 0; room < roomCount; room++) {

                // Check classroom capacity
                if (rooms[room].capacity >=
                    courses[i].students) {

                    // Check room and faculty availability
                    if (isAvailable(i, room, slot) &&
                        allocationCount < MAX_ALLOCATIONS) {

                        allocations[allocationCount].courseIndex = i;
                        allocations[allocationCount].roomIndex = room;
                        allocations[allocationCount].startSlot = slot;

                        allocationCount++;
                        found = 1;

                        break;
                    }
                }
            }
        }

        if (!found && !benchmarkMode) {
            printf("Could not schedule course: %s\n",
                   courses[i].name);
        }
    }

    if (!benchmarkMode) {
        printf("\nTimetable generation completed!\n");
        printf("Scheduled courses: %d out of %d\n",
               allocationCount, courseCount);
    }
}

void generateTimetableBestFit() {
    int i, slot, room;
    int found;
    int bestRoom;
    int bestCapacity;

    if (courseCount == 0 || roomCount == 0) {
        printf("Add courses and classrooms first!\n");
        return;
    }

    allocationCount = 0;

    selectionSort(courses, courseCount);

    if (!benchmarkMode) {
        printf("\nGenerating timetable using Best-Fit strategy...\n");
    }

    for (i = 0; i < courseCount; i++) {
        found = 0;

        for (slot = 1;
             slot <= MAX_SLOTS - courses[i].duration + 1 && !found;
             slot++) {

            bestRoom = -1;
            bestCapacity = 999999;

            for (room = 0; room < roomCount; room++) {

                if (rooms[room].capacity >= courses[i].students &&
                    rooms[room].capacity < bestCapacity &&
                    isAvailable(i, room, slot) &&
                    allocationCount < MAX_ALLOCATIONS) {

                    bestRoom = room;
                    bestCapacity = rooms[room].capacity;
                }
            }

            if (bestRoom != -1) {
                allocations[allocationCount].courseIndex = i;
                allocations[allocationCount].roomIndex = bestRoom;
                allocations[allocationCount].startSlot = slot;

                allocationCount++;
                found = 1;
            }
        }

        if (!found && !benchmarkMode) {
            printf("Could not schedule course: %s\n",
                   courses[i].name);
        }
    }

    if (!benchmarkMode) {
        printf("\nBest-Fit timetable generation completed!\n");
        printf("Scheduled courses: %d out of %d\n",
               allocationCount, courseCount);
    }
}
// Check that a generated timetable has no room or faculty clashes.
int allocationsAreValid() {
    int i, j;

    for (i = 0; i < allocationCount; i++) {
        int courseA = allocations[i].courseIndex;
        if (courseA < 0 || courseA >= courseCount ||
            allocations[i].roomIndex < 0 || allocations[i].roomIndex >= roomCount ||
            allocations[i].startSlot < 1 ||
            allocations[i].startSlot + courses[courseA].duration - 1 > MAX_SLOTS ||
            rooms[allocations[i].roomIndex].capacity < courses[courseA].students)
            return 0;

        for (j = i + 1; j < allocationCount; j++) {
            int courseB = allocations[j].courseIndex;
            if (courseB < 0 || courseB >= courseCount) return 0;

            if (hasOverlap(allocations[i].startSlot, courses[courseA].duration,
                           allocations[j].startSlot, courses[courseB].duration)) {
                if (allocations[i].roomIndex == allocations[j].roomIndex ||
                    strcmp(courses[courseA].faculty, courses[courseB].faculty) == 0)
                    return 0;
            }
        }
    }
    return 1;
}

// ==========================================
// ROOM UTILISATION REPORT
// ==========================================

void showRoomUtilisation() {

    int i, r, c;
    int occupiedSlots[MAX_ROOMS] = {0};
    int assignedCourses[MAX_ROOMS] = {0};
    float utilisation;

    if (allocationCount == 0) {
        printf("Generate a timetable first.\n");
        return;
    }

    for (i = 0; i < allocationCount; i++) {

        c = allocations[i].courseIndex;
        r = allocations[i].roomIndex;

        occupiedSlots[r] += courses[c].duration;
        assignedCourses[r]++;
    }

    printf("\n========== ROOM UTILISATION REPORT ==========\n");

    printf("%-15s %-18s %-18s %-18s %-12s\n",
           "CLASSROOM", "COURSES ASSIGNED",
           "OCCUPIED SLOTS", "UTILISATION", "FREE SLOTS");

    for (i = 0; i < roomCount; i++) {

        utilisation = (float)occupiedSlots[i] / MAX_SLOTS * 100;
        char utilisationText[20];
        sprintf(utilisationText, "%.2f%%", utilisation);
        printf("%-15s %-18d %-18d %-18s %-12d\n",
               rooms[i].name,
               assignedCourses[i],
               occupiedSlots[i],
               utilisationText,
               MAX_SLOTS - occupiedSlots[i]);
    }
}

// ==========================================
// 13. DISPLAY TIMETABLE
// ==========================================

void displayTimetable() {
    int i;
    int c, r;

    if (allocationCount == 0) {
        printf("No timetable generated yet.\n");
        return;
    }

    printf("\n========== GENERATED TIMETABLE ==========\n");

    printf("%-15s %-15s %-15s %-12s %-12s\n",
           "COURSE", "FACULTY", "CLASSROOM",
           "START SLOT", "END SLOT");

    for (i = 0; i < allocationCount; i++) {

        c = allocations[i].courseIndex;
        r = allocations[i].roomIndex;

        printf("%-15s %-15s %-15s %-12d %-12d\n",
               courses[c].name,
               courses[c].faculty,
               rooms[r].name,
               allocations[i].startSlot,
               allocations[i].startSlot +
               courses[c].duration - 1);
    }

    printf("\nTotal scheduled: %d/%d\n",
           allocationCount, courseCount);
}

// ==========================================
// 14. CONSTRAINT DIAGNOSTICS
// ==========================================

void showDiagnostics() {
    int i, possibleRooms;
    int unscheduled = 0;

    printf("\n========== CONSTRAINT DIAGNOSTICS ==========\n");

    if (courseCount == 0) {
        printf("No courses to analyse.\n");
        return;
    }

    for (i = 0; i < courseCount; i++) {

        possibleRooms = 0;

        for (int j = 0; j < roomCount; j++) {

            if (rooms[j].capacity >= courses[i].students) {
                possibleRooms++;
            }
        }

        if (possibleRooms == 0) {
            printf("Course %s: No classroom has sufficient capacity.\n",
                   courses[i].name);
            unscheduled++;
        }
    }

    if (allocationCount < courseCount) {

        printf("\nSome courses could not be scheduled.\n");

        for (i = 0; i < courseCount; i++) {

            int scheduled = 0;

            for (int j = 0; j < allocationCount; j++) {

                if (allocations[j].courseIndex == i) {
                    scheduled = 1;
                    break;
                }
            }

            if (!scheduled) {
                printf("Unscheduled course: %s\n",
                       courses[i].name);

                if (findCourse(courses[i].id) != -1) {
                    printf("Check faculty availability, room capacity and time slots.\n");
                }
            }
        }
    }

    if (allocationCount == courseCount) {
        printf("All courses have been scheduled successfully!\n");
    }

    printf("Courses with no suitable classroom: %d\n", unscheduled);
}

// ==========================================
// 15. CSV EXPORT
// ==========================================

void exportTimetable() {

    FILE *file;
    int i, c, r;

    file = fopen("timetable.csv", "w");

    if (file == NULL) {
        printf("Unable to create CSV file.\n");
        return;
    }

    fprintf(file,
            "Course,Faculty,Classroom,StartSlot,EndSlot\n");

    for (i = 0; i < allocationCount; i++) {

        c = allocations[i].courseIndex;
        r = allocations[i].roomIndex;

        fprintf(file, "%s,%s,%s,%d,%d\n",
                courses[c].name,
                courses[c].faculty,
                rooms[r].name,
                allocations[i].startSlot,
                allocations[i].startSlot +
                courses[c].duration - 1);
    }

    fclose(file);

    printf("Timetable exported to timetable.csv successfully!\n");
}

// ==========================================
// 16. SAMPLE DATA
// ==========================================

void loadSampleData() {

    if (courseCount > 0 || roomCount > 0) {
        printf("Sample data can only be loaded into an empty project.\n");
        return;
    }

    courses[0] = (Course){101, "DSA", "Amit", 40, 2};
    courses[1] = (Course){102, "DBMS", "Neha", 35, 1};
    courses[2] = (Course){103, "Python", "Amit", 30, 2};
    courses[3] = (Course){104, "Maths", "Rahul", 50, 1};
    courses[4] = (Course){105, "Networks", "Priya", 25, 1};

    courseCount = 5;

    rooms[0] = (Classroom){201, "Room_A", 60};
    rooms[1] = (Classroom){202, "Room_B", 40};
    rooms[2] = (Classroom){203, "Room_C", 30};

    roomCount = 3;

    printf("Sample data loaded successfully!\n");
}

// ==========================================
// BENCHMARK RUNNER
// ==========================================

// Compare whether each sorting algorithm produces descending durations.
void compareSortingAlgorithms() {
    Course original[MAX_COURSES];
    Course selectionArray[MAX_COURSES];
    Course mergeArray[MAX_COURSES];
    Course quickArray[MAX_COURSES];
    int sizes[] = {5, 20, 50, 50};
    int types[] = {0, 0, 0, 1};
    char *names[] = {"SMALL", "MEDIUM", "LARGE", "ADVERSARIAL"};
    clock_t start, end;
    double selectionTime, mergeTime, quickTime;
    int i, j, k;
    int repetitions = 500;

    printf("\n========== SORTING BENCHMARK ==========\n");
    printf("Times are average seconds over %d runs.\n", repetitions);

    for (i = 0; i < 4; i++) {
        int n = sizes[i];
        clock_t selectionTicks = 0, mergeTicks = 0, quickTicks = 0;

        generateBenchmarkData(original, n, types[i]);

        for (j = 0; j < repetitions; j++) {
            for (k = 0; k < n; k++) selectionArray[k] = original[k];
            start = clock();
            selectionSort(selectionArray, n);
            end = clock();
            selectionTicks += end - start;

            for (k = 0; k < n; k++) mergeArray[k] = original[k];
            start = clock();
            mergeSort(mergeArray, 0, n - 1);
            end = clock();
            mergeTicks += end - start;

            for (k = 0; k < n; k++) quickArray[k] = original[k];
            start = clock();
            quickSort(quickArray, 0, n - 1);
            end = clock();
            quickTicks += end - start;
        }

        selectionTime = (double)selectionTicks / CLOCKS_PER_SEC / repetitions;
        mergeTime = (double)mergeTicks / CLOCKS_PER_SEC / repetitions;
        quickTime = (double)quickTicks / CLOCKS_PER_SEC / repetitions;

        printf("\nDataset: %s (%d courses)\n", names[i], n);
        printf("Algorithm       Avg time (sec)   Correctness\n");
        printf("----------------------------------------------\n");
        printf("Selection Sort  %.8f       %s\n", selectionTime,
               isSorted(selectionArray, n) ? "PASS" : "FAIL");
        printf("Merge Sort      %.8f       %s\n", mergeTime,
               isSorted(mergeArray, n) ? "PASS" : "FAIL");
        printf("Quick Sort      %.8f       %s\n", quickTime,
               isSorted(quickArray, n) ? "PASS" : "FAIL");
    }

    printf("\nSorting auxiliary space complexity:\n");
    printf("Selection Sort: O(1)\n");
    printf("Merge Sort:     O(n)\n");
    printf("Quick Sort:     O(log n) average, O(n) worst case\n");
}

// Compare First-Fit and Best-Fit using the same generated timetable data.
void benchmarkAllocationStrategies() {
    Course savedCourses[MAX_COURSES];
    Classroom savedRooms[MAX_ROOMS];
    Allocation savedAllocations[MAX_ALLOCATIONS];
    int savedCourseCount = courseCount;
    int savedRoomCount = roomCount;
    int savedAllocationCount = allocationCount;
    int sizes[] = {5, 20, 50, 50};
    char *names[] = {"SMALL", "MEDIUM", "LARGE", "CAPACITY-SHOCK"};
    clock_t start, end;
    double firstFitTime, bestFitTime;
    int firstFitScheduled, bestFitScheduled;
    double firstFitUtilisation, bestFitUtilisation;
    int firstFitValid, bestFitValid;
    int i, j;

    for (i = 0; i < savedCourseCount; i++) savedCourses[i] = courses[i];
    for (i = 0; i < savedRoomCount; i++) savedRooms[i] = rooms[i];
    for (i = 0; i < savedAllocationCount; i++) savedAllocations[i] = allocations[i];

    printf("\n========== ALLOCATION STRATEGY BENCHMARK ==========\n");
    printf("Both strategies receive identical courses and classrooms.\n");

    benchmarkMode = 1;

    for (i = 0; i < 4; i++) {
        courseCount = sizes[i];
        roomCount = 5;
        allocationCount = 0;

        for (j = 0; j < courseCount; j++) {
            courses[j] = (Course){0};
            courses[j].id = j + 1;
            sprintf(courses[j].name, "Course%d", j + 1);
            sprintf(courses[j].faculty, "Faculty%d", j % 10);
            courses[j].students = (i == 3) ? 75 : 20 + (j * 11) % 55;
            courses[j].duration = (i == 3) ? 4 : 1 + (j * 3) % 4;
        }

        for (j = 0; j < roomCount; j++) {
            rooms[j].id = j + 1;
            sprintf(rooms[j].name, "Room%d", j + 1);
            rooms[j].capacity = 30 + j * 15;
        }

        start = clock();
        generateTimetable();
        end = clock();
        firstFitTime = (double)(end - start) / CLOCKS_PER_SEC;
        firstFitScheduled = allocationCount;
        firstFitValid = allocationsAreValid();
        firstFitUtilisation = 0.0;
        for (j = 0; j < allocationCount; j++)
            firstFitUtilisation += courses[allocations[j].courseIndex].duration;
        firstFitUtilisation = firstFitUtilisation / (roomCount * MAX_SLOTS) * 100.0;

        // Reset to exactly the same input before running Best-Fit.
        for (j = 0; j < courseCount; j++) {
            courses[j].id = j + 1;
            sprintf(courses[j].name, "Course%d", j + 1);
            sprintf(courses[j].faculty, "Faculty%d", j % 10);
            courses[j].students = (i == 3) ? 75 : 20 + (j * 11) % 55;
            courses[j].duration = (i == 3) ? 4 : 1 + (j * 3) % 4;
        }

        start = clock();
        generateTimetableBestFit();
        end = clock();
        bestFitTime = (double)(end - start) / CLOCKS_PER_SEC;
        bestFitScheduled = allocationCount;
        bestFitValid = allocationsAreValid();
        bestFitUtilisation = 0.0;
        for (j = 0; j < allocationCount; j++)
            bestFitUtilisation += courses[allocations[j].courseIndex].duration;
        bestFitUtilisation = bestFitUtilisation / (roomCount * MAX_SLOTS) * 100.0;

        printf("\nDataset: %s (%d courses, %d classrooms)\n",
               names[i], courseCount, roomCount);
        printf("Strategy     Time(sec)    Scheduled   Utilisation   Valid\n");
        printf("---------------------------------------------------------\n");
        printf("First-Fit    %.8f   %2d/%-2d      %6.2f%%       %s\n",
               firstFitTime, firstFitScheduled, courseCount,
               firstFitUtilisation, firstFitValid ? "PASS" : "FAIL");
        printf("Best-Fit     %.8f   %2d/%-2d      %6.2f%%       %s\n",
               bestFitTime, bestFitScheduled, courseCount,
               bestFitUtilisation, bestFitValid ? "PASS" : "FAIL");
    }

    benchmarkMode = 0;

    // Restore the user's original project data and timetable.
    courseCount = savedCourseCount;
    roomCount = savedRoomCount;
    allocationCount = savedAllocationCount;
    for (i = 0; i < savedCourseCount; i++) courses[i] = savedCourses[i];
    for (i = 0; i < savedRoomCount; i++) rooms[i] = savedRooms[i];
    for (i = 0; i < savedAllocationCount; i++) allocations[i] = savedAllocations[i];

    printf("\nAllocation strategies use O(1) auxiliary working space,\n");
    printf("excluding stored courses, classrooms and allocations.\n");
}

void runBenchmarkSuite() {
    compareSortingAlgorithms();
    benchmarkAllocationStrategies();
}

// ==========================================
// ACTIVITY SELECTION - GREEDY ALGORITHM
// ==========================================

void activitySelection() {
    Activity activities[MAX_COURSES];
    Activity temp;
    int n, i, j;
    int lastFinish;
    int selectedCount = 0;

    n = readInteger("Enter number of activities: ");

    if (n <= 0 || n > MAX_COURSES) {
        printf("Invalid number of activities!\n");
        return;
    }

    // Input activities
    for (i = 0; i < n; i++) {
        printf("\nEnter name of activity %d: ", i + 1);
        scanf("%49s", activities[i].name);

        activities[i].start = readInteger("Enter start time: ");
        activities[i].end = readInteger("Enter finish time: ");

        if (activities[i].start >= activities[i].end) {
            printf("Invalid time interval!\n");
            return;
        }
    }

    // Sort activities by finish time
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (activities[j].end > activities[j + 1].end) {
                temp = activities[j];
                activities[j] = activities[j + 1];
                activities[j + 1] = temp;
            }
        }
    }

    // Greedy selection
    printf("\n========== SELECTED ACTIVITIES ==========\n");

    lastFinish = -1;

    for (i = 0; i < n; i++) {
        if (activities[i].start >= lastFinish) {
            printf("%s  Start: %d  Finish: %d\n",
                   activities[i].name,
                   activities[i].start,
                   activities[i].end);

            lastFinish = activities[i].end;
            selectedCount++;
        }
    }

    printf("\nMaximum non-overlapping activities: %d\n",
           selectedCount);
}

// ==========================================
// INTERVAL PARTITIONING - GREEDY ALGORITHM
// ==========================================

void intervalPartitioning() {
    Activity activities[MAX_COURSES];
    int roomFinish[MAX_COURSES];
    int roomAssigned[MAX_COURSES];

    int n, i, j, roomCount = 0;
    int assignedRoom;

    n = readInteger("Enter number of activities: ");

    if (n <= 0 || n > MAX_COURSES) {
        printf("Invalid number of activities!\n");
        return;
    }

    // Input activities
    for (i = 0; i < n; i++) {
        printf("\nEnter activity name %d: ", i + 1);
        scanf("%49s", activities[i].name);

        activities[i].start = readInteger("Enter start time: ");
        activities[i].end = readInteger("Enter finish time: ");

        if (activities[i].start >= activities[i].end) {
            printf("Invalid time interval!\n");
            return;
        }
    }

    // Sort activities by starting time
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (activities[j].start > activities[j + 1].start) {
                Activity temp = activities[j];
                activities[j] = activities[j + 1];
                activities[j + 1] = temp;
            }
        }
    }

    // Assign activities to rooms
    for (i = 0; i < n; i++) {
        assignedRoom = -1;

        for (j = 0; j < roomCount; j++) {
            if (roomFinish[j] <= activities[i].start) {
                assignedRoom = j;
                break;
            }
        }

        if (assignedRoom == -1) {
            assignedRoom = roomCount;
            roomCount++;
        }

        roomFinish[assignedRoom] = activities[i].end;
        roomAssigned[i] = assignedRoom;
    }

    // Display room allocation
    printf("\n========== INTERVAL PARTITIONING ==========\n");

    for (i = 0; i < n; i++) {
        printf("%s  Start: %d  Finish: %d  Room: %d\n",
               activities[i].name,
               activities[i].start,
               activities[i].end,
               roomAssigned[i] + 1);
    }

    printf("\nMinimum number of rooms required: %d\n", roomCount);
}

// ==========================================
// 17. MAIN MENU
// ==========================================

int main() {

    int choice;

    do {

        printf("\n");
        printf("============================================\n");
        printf(" UNIVERSITY TIMETABLE AND CLASSROOM ENGINE\n");
        printf("============================================\n");

        printf("\n========== UNIVERSITY TIMETABLE SYSTEM ==========\n");
        printf("1. Add Course\n");
        printf("2. Add Classroom\n");
        printf("3. Display Courses\n");
        printf("4. Display Classrooms\n");
        printf("5. Selection Sort Courses\n");
        printf("6. Merge Sort Courses\n");
        printf("7. Quick Sort Courses\n");
        printf("8. Iterative Binary Search\n");
        printf("9. Recursive Binary Search\n");
        printf("10. Generate Timetable (First-Fit)\n");
        printf("11. Display Timetable\n");
        printf("12. Constraint Diagnostics\n");
        printf("13. Export CSV\n");
        printf("14. Load Sample Data\n");
        printf("15. Generate Timetable (Best-Fit)\n");
        printf("16. Room Utilisation Report\n");
        printf("17. Activity Selection (Greedy)\n");
        printf("18. Interval Partitioning (Greedy)\n");
        printf("19. Run Benchmark Suite\n");
        printf("20. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {

            while (getchar() != '\n');

            continue;
        }

        
    switch (choice) {

        case 1:
            addCourse();
            break;

        case 2:
            addClassroom();
            break;

        case 3:
            displayCourses();
            break;

        case 4:
            displayClassrooms();
            break;

        case 5: {
            Course sortedCourses[MAX_COURSES];

            for (int i = 0; i < courseCount; i++) {
                sortedCourses[i] = courses[i];
           }

            selectionSort(sortedCourses, courseCount);

            printf("\nCourses sorted using Selection Sort:\n");

            for (int i = 0; i < courseCount; i++) {
                printf("%s - Duration: %d\n",
                    sortedCourses[i].name,
                    sortedCourses[i].duration);
           }
           break;
       }

        case 6: {
            Course sortedCourses[MAX_COURSES];

            for (int i = 0; i < courseCount; i++) {
                sortedCourses[i] = courses[i];
            }
        

            mergeSort(sortedCourses, 0, courseCount - 1);

            printf("\nCourses sorted using Merge Sort:\n");

            for (int i = 0; i < courseCount; i++) {
                printf("%s - Duration: %d\n",
                        sortedCourses[i].name,
                        sortedCourses[i].duration);
           }
            break;
        }

        case 7: {
            Course sortedCourses[MAX_COURSES];

            for (int i = 0; i < courseCount; i++) {
                sortedCourses[i] = courses[i];
           }

            quickSort(sortedCourses, 0, courseCount - 1);

            printf("\nCourses sorted using Quick Sort:\n");

            for (int i = 0; i < courseCount; i++) {
                printf("%s - Duration: %d\n",
                    sortedCourses[i].name,
                    sortedCourses[i].duration);
            }
            break;
        }
        case 8: {
            Course sortedCourses[MAX_COURSES];
            int key, result;

            if (courseCount == 0) {
                printf("No courses available. Add courses first.\n");
                break;
          }

            for (int i = 0; i < courseCount; i++) {
                sortedCourses[i] = courses[i];
            }

            sortCoursesByID(sortedCourses, courseCount);

            key = readInteger("Enter Course ID to search: ");

            result = iterativeBinarySearch(sortedCourses, courseCount, key);

            if (result != -1) {
                printf("\nCourse Found!\n");
                printf("ID: %d\n", sortedCourses[result].id);
                printf("Name: %s\n", sortedCourses[result].name);
                printf("Faculty: %s\n", sortedCourses[result].faculty);
                printf("Students: %d\n", sortedCourses[result].students);
                printf("Duration: %d slots\n", sortedCourses[result].duration);
            }
            else {
                printf("\nCourse not found!\n");
           }

            break;
}
        case 9: {
            Course sortedCourses[MAX_COURSES];
            int key, result;

            if (courseCount == 0) {
                printf("No courses available. Add courses first.\n");
                break;
          }

            for (int i = 0; i < courseCount; i++) {
                sortedCourses[i] = courses[i];
          }

            sortCoursesByID(sortedCourses, courseCount);

            key = readInteger("Enter Course ID to search: ");

            result = recursiveBinarySearch(sortedCourses, 0, courseCount - 1, key);

            if (result != -1) {
                printf("\nCourse Found!\n");
                printf("ID: %d\n", sortedCourses[result].id);
                printf("Name: %s\n", sortedCourses[result].name);
                printf("Faculty: %s\n", sortedCourses[result].faculty);
                printf("Students: %d\n", sortedCourses[result].students);
                printf("Duration: %d slots\n", sortedCourses[result].duration);
        }
            else {
                printf("\nCourse not found!\n");
       }

            break;
}

        case 10:
            generateTimetable();
            break;

        case 11:
            displayTimetable();
            break;

        case 12:
            showDiagnostics();
            break;

        case 13:
            exportTimetable();
            break;

        case 14:
            loadSampleData();
            break;

        case 15:
            generateTimetableBestFit();
            break;

        case 16:
            showRoomUtilisation();
            break;

        case 17:
            activitySelection();
            break;

        case 18:
            intervalPartitioning();
            break;

        case 19:
            runBenchmarkSuite();
            break;

        case 20:
            printf("Thank you for using the Timetable System!\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
            break;
        }

    } while (choice != 20);

    return 0;
}
