#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LENGTH 50
#define DATA_FILE "grades.csv"
#define INPUT_LENGTH 128

typedef struct {
    char name[NAME_LENGTH];
    double score;
} Student;

static Student students[MAX_STUDENTS];
static size_t student_count;

static int read_line(const char *prompt, char *buffer, size_t size) {
    size_t length;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
        return 1;
    }

    if (length == size - 1) {
        int character;
        while ((character = getchar()) != '\n' && character != EOF) {
        }
        return -1;
    }

    return 1;
}

static int read_number(const char *prompt, double *value) {
    char input[INPUT_LENGTH];
    char *number_end;
    char *end;
    int result = read_line(prompt, input, sizeof(input));

    if (result <= 0) {
        return result;
    }

    errno = 0;
    *value = strtod(input, &number_end);
    if (number_end == input || errno == ERANGE || !isfinite(*value)) {
        return -1;
    }
    end = number_end;
    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (*end != '\0') {
        return -1;
    }
    return 1;
}

static int names_match(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return 0;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

static const char *letter_grade(double score) {
    if (score >= 90.0) return "A";
    if (score >= 80.0) return "B";
    if (score >= 70.0) return "C";
    if (score >= 60.0) return "D";
    return "F";
}

static int save_students(void) {
    FILE *file = fopen(DATA_FILE, "w");
    size_t i;

    if (file == NULL) {
        perror("Could not save student records");
        return 0;
    }

    for (i = 0; i < student_count; i++) {
        if (fprintf(file, "%s,%.2f\n", students[i].name, students[i].score) < 0) {
            perror("Could not write student records");
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        perror("Could not finish saving student records");
        return 0;
    }
    return 1;
}

static void load_students(void) {
    char line[INPUT_LENGTH];
    FILE *file = fopen(DATA_FILE, "r");

    if (file == NULL) {
        if (errno != ENOENT) {
            perror("Could not open student records");
        }
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        char name[NAME_LENGTH];
        double score;
        char extra;

        if (student_count == MAX_STUDENTS) {
            printf("Record limit reached; remaining saved records were not loaded.\n");
            break;
        }
        if (sscanf(line, "%49[^,],%lf %c", name, &score, &extra) == 2 &&
            name[0] != '\0' && isfinite(score) && score >= 0.0 && score <= 100.0) {
            strcpy(students[student_count].name, name);
            students[student_count].score = score;
            student_count++;
        } else {
            printf("Skipped an invalid record in %s.\n", DATA_FILE);
        }
    }

    if (ferror(file)) {
        perror("Could not read student records");
    }
    fclose(file);
}

static void add_student(void) {
    char name[INPUT_LENGTH];
    double score;
    int result;

    if (student_count == MAX_STUDENTS) {
        printf("The student list is full (%d records maximum).\n", MAX_STUDENTS);
        return;
    }

    result = read_line("Student name: ", name, sizeof(name));
    if (result == 0) {
        return;
    }
    if (result < 0 || name[0] == '\0' || strlen(name) >= NAME_LENGTH ||
        strchr(name, ',') != NULL) {
        printf("Enter a non-empty name under %d characters without commas.\n",
               NAME_LENGTH);
        return;
    }

    result = read_number("Score (0-100): ", &score);
    if (result == 0) {
        return;
    }
    if (result < 0 || score < 0.0 || score > 100.0) {
        printf("Enter a valid score between 0 and 100.\n");
        return;
    }

    strcpy(students[student_count].name, name);
    students[student_count].score = score;
    student_count++;

    if (save_students()) {
        printf("Student record saved.\n");
    } else {
        student_count--;
        printf("The record was not added because it could not be saved.\n");
    }
}

static void list_students(void) {
    size_t i;

    if (student_count == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n%-4s %-49s %-8s %s\n", "No.", "Name", "Score", "Grade");
    printf("---------------------------------------------------------------------\n");
    for (i = 0; i < student_count; i++) {
        printf("%-4zu %-49s %-8.2f %s\n", i + 1, students[i].name,
               students[i].score, letter_grade(students[i].score));
    }
}

static void search_student(void) {
    char query[INPUT_LENGTH];
    size_t i;
    int found = 0;
    int result = read_line("Name to search: ", query, sizeof(query));

    if (result == 0) {
        return;
    }
    if (result < 0 || query[0] == '\0') {
        printf("Enter a non-empty search name.\n");
        return;
    }

    for (i = 0; i < student_count; i++) {
        if (names_match(students[i].name, query)) {
            printf("%s: %.2f (%s)\n", students[i].name, students[i].score,
                   letter_grade(students[i].score));
            found = 1;
        }
    }
    if (!found) {
        printf("No student named \"%s\" was found.\n", query);
    }
}

int main(void) {
    int running = 1;

    load_students();
    printf("Student Grade Manager\n");
    printf("Loaded %zu student record(s).\n", student_count);

    while (running) {
        double choice;
        int result;

        printf("\n1. Add student\n2. List students\n3. Search by name\n4. Exit\n");
        result = read_number("Choose an option: ", &choice);
        if (result == 0) {
            break;
        }
        if (result < 0 || choice < 1.0 || choice > 4.0 ||
            choice != (int)choice) {
            printf("Choose a whole number from 1 to 4.\n");
            continue;
        }

        switch ((int)choice) {
            case 1:
                add_student();
                break;
            case 2:
                list_students();
                break;
            case 3:
                search_student();
                break;
            case 4:
                running = 0;
                break;
            default:
                printf("Choose a whole number from 1 to 4.\n");
        }
    }

    printf("Goodbye.\n");
    return 0;
}
