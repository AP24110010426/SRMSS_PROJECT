#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE      "student.txt"
#define CREDENTIALS_FILE  "credential.txt"

struct Student {
    int roll;
    char name[50];
    float marks;
};

/* globals to hold logged-in user info */
char currentUser[32];
char currentRole[32];

/* function prototypes */
int loginsystem(void);
void mainMenu(void);
void adminMenu(void);
void staffMenu(void);
void guestMenu(void);

void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

int main(void) {
    if (loginsystem()) {
        mainMenu();
    } else {
        printf("\nLogin failed. Exiting...\n");
    }
    return 0;
}

/* Simple login system:
   credential.txt should contain lines like:
   alice password ADMIN
   bob   1234     STAFF
*/
int loginsystem(void) {
    char username[32], password[32];
    char fileUser[32], filePass[32], fileRole[32];
    FILE *fp;

    printf("===== LOGIN SCREEN =====\n");
    printf("Username: ");
    if (scanf("%31s", username) != 1) return 0;
    printf("Password: ");
    if (scanf("%31s", password) != 1) return 0;

    fp = fopen(CREDENTIALS_FILE, "r");
    if (!fp) {
        perror("Error opening credentials file");
        return 0;
    }

    while (fscanf(fp, "%31s %31s %31s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            strncpy(currentUser, fileUser, sizeof(currentUser)-1);
            strncpy(currentRole, fileRole, sizeof(currentRole)-1);
            currentUser[sizeof(currentUser)-1] = '\0';
            currentRole[sizeof(currentRole)-1] = '\0';
            fclose(fp);
            printf("Login successful. Role: %s\n", currentRole);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void mainMenu(void) {
    if (strcmp(currentRole, "ADMIN") == 0) {
        adminMenu();
    } else if (strcmp(currentRole, "STAFF") == 0) {
        staffMenu();
    } else {
        guestMenu();
    }
}

void adminMenu(void) {
    int choice;
    do {
        printf("\n====== ADMIN MENU ======\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { /* clear invalid input */ 
            int c; while ((c = getchar()) != '\n' && c != EOF); 
            choice = -1;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Logging out...\n"); return;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (1);
}

void staffMenu(void) {
    int choice;
    do {
        printf("\n====== STAFF MENU ======\n");
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { int c; while ((c = getchar()) != '\n' && c != EOF); choice = -1; }

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;
            case 3: printf("Logging out...\n"); return;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (1);
}

void guestMenu(void) {
    printf("\n====== GUEST MENU ======\n");
    printf("Limited access. Contact admin for more privileges.\n");
}

/* Add a student appended to STUDENT_FILE */
void addStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "a");
    struct Student st;

    if (!fp) {
        perror("Error opening student file for append");
        return;
    }

    printf("\nEnter Roll: ");
    if (scanf("%d", &st.roll) != 1) { printf("Invalid roll.\n"); fclose(fp); return; }
    printf("Enter Name (no spaces): ");
    if (scanf("%49s", st.name) != 1) { printf("Invalid name.\n"); fclose(fp); return; }
    printf("Enter Marks: ");
    if (scanf("%f", &st.marks) != 1) { printf("Invalid marks.\n"); fclose(fp); return; }

    fprintf(fp, "%d %s %.2f\n", st.roll, st.name, st.marks);
    fclose(fp);
    printf("Student added successfully!\n");
}

/* Display all students */
void displayStudents(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    struct Student st;

    if (!fp) {
        perror("Error opening student file for reading");
        return;
    }

    printf("\nRoll\tName\tMarks\n");
    printf("---------------------------\n");
    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) == 3) {
        printf("%d\t%s\t%.2f\n", st.roll, st.name, st.marks);
    }
    fclose(fp);
}

/* Search student by roll number */
void searchStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    struct Student st;
    int roll, found = 0;

    if (!fp) {
        perror("Error opening student file for reading");
        return;
    }

    printf("Enter Roll to search: ");
    if (scanf("%d", &roll) != 1) { printf("Invalid roll.\n"); fclose(fp); return; }

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll == roll) {
            printf("\nRecord Found:\n");
            printf("Roll : %d\nName : %s\nMarks: %.2f\n", st.roll, st.name, st.marks);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Record not found.\n");
    }
    fclose(fp);
}

/* Update a student's record (by roll). Rewrites file to a temp file */
void updateStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *tmp;
    struct Student st;
    int roll, found = 0;

    if (!fp) {
        perror("Error opening student file for reading");
        return;
    }

    printf("Enter Roll to update: ");
    if (scanf("%d", &roll) != 1) { printf("Invalid roll.\n"); fclose(fp); return; }

    tmp = fopen("tmp.txt", "w");
    if (!tmp) {
        perror("Error opening temporary file");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll == roll) {
            found = 1;
            printf("Existing - Roll: %d, Name: %s, Marks: %.2f\n", st.roll, st.name, st.marks);
            printf("Enter new Name (no spaces): ");
            if (scanf("%49s", st.name) != 1) { printf("Invalid name.\n"); fclose(fp); fclose(tmp); return; }
            printf("Enter new Marks: ");
            if (scanf("%f", &st.marks) != 1) { printf("Invalid marks.\n"); fclose(fp); fclose(tmp); return; }
            fprintf(tmp, "%d %s %.2f\n", st.roll, st.name, st.marks);
        } else {
            fprintf(tmp, "%d %s %.2f\n", st.roll, st.name, st.marks);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!found) {
        printf("Roll %d not found. No update performed.\n", roll);
        remove("tmp.txt");
    } else {
        if (remove(STUDENT_FILE) != 0) perror("Warning: could not remove original file");
        if (rename("tmp.txt", STUDENT_FILE) != 0) perror("Warning: could not rename temp file");
        else printf("Record updated successfully.\n");
    }
}

/* Delete a student's record (by roll). Rewrites file to a temp file */
void deleteStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *tmp;
    struct Student st;
    int roll, found = 0;

    if (!fp) {
        perror("Error opening student file for reading");
        return;
    }

    printf("Enter Roll to delete: ");
    if (scanf("%d", &roll) != 1) { printf("Invalid roll.\n"); fclose(fp); return; }

    tmp = fopen("tmp.txt", "w");
    if (!tmp) {
        perror("Error opening temporary file");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll == roll) {
            found = 1;
            /* skip writing this record to delete it */
            continue;
        } else {
            fprintf(tmp, "%d %s %.2f\n", st.roll, st.name, st.marks);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!found) {
        printf("Roll %d not found. No deletion performed.\n", roll);
        remove("tmp.txt");
    } else {
        if (remove(STUDENT_FILE) != 0) perror("Warning: could not remove original file");
        if (rename("tmp.txt", STUDENT_FILE) != 0) perror("Warning: could not rename temp file");
        else printf("Record deleted successfully.\n");
    }
}