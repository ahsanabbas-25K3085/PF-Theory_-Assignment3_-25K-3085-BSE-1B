#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#define NAME_LEN 100
#define BATCH_LEN 32
#define TYPE_LEN 8
#define DATE_LEN 11 

typedef struct
 {
    int studentID;
    char fullName[NAME_LEN];
    char batch[BATCH_LEN];
    char membershipType[TYPE_LEN]; 
    char registrationDate[DATE_LEN];
    char dob[DATE_LEN];
    char interest[8]; 
} Student;

typedef struct
 {
    Student *arr;
    size_t size;
    size_t capacity;
} DB;

void initDB(DB *db) 
{
    db->arr = NULL; db->size = 0; db->capacity = 0;
}

void freeDB(DB *db) 
{
    free(db->arr);
    db->arr = NULL;
    db->size = db->capacity = 0;
}

int ensureDBCapacity(DB *db, size_t min)
 {
    if (db->capacity >= min) return 1;
    size_t newcap = db->capacity ? db->capacity * 2 : 8;
    while (newcap < min) newcap *= 2;
    Student *tmp = realloc(db->arr, newcap * sizeof(Student));
    if (!tmp) return 0;
    db->arr = tmp; db->capacity = newcap;
    return 1;
}

int loadDatabase(const char *filename, DB *db)
 {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        if (errno == ENOENT) 
		{ 
            db->arr = NULL; db->size = db->capacity = 0; return 1;
        } else { perror("fopen"); return 0; }
    }
   
    fseek(f, 0, SEEK_END);
    long fileSize = ftell(f); rewind(f);
    size_t count = fileSize / sizeof(Student);
    if (!ensureDBCapacity(db, count)) { fclose(f); perror("realloc"); return 0; }
    size_t readCount = fread(db->arr, sizeof(Student), count, f);
    if (readCount != count) { perror("fread"); fclose(f); return 0; }
    db->size = count;
    fclose(f);
    return 1;
}

int saveDatabase(const char *filename, const DB *db)
 {
    FILE *f = fopen(filename, "wb");
    if (!f) { perror("fopen"); return 0; }
    if (db->size > 0) 
	{
        if (fwrite(db->arr, sizeof(Student), db->size, f) != db->size) { perror("fwrite"); fclose(f); return 0; }
    }
    fclose(f);
    return 1;
}

int findIndexByID(const DB *db, int id)
 {
 	size_t i;
    for (i = 0; i < db->size; ++i) if (db->arr[i].studentID == id) return (int)i;
    return -1;
}

int addStudent(const Student *s, DB *db, const char *filename) 
{
    if (findIndexByID(db, s->studentID) != -1) {
        printf("Duplicate student ID %d\n", s->studentID); return 0;
    }
    if (!ensureDBCapacity(db, db->size + 1)) { perror("realloc"); return 0; }
    db->arr[db->size++] = *s;
    if (!saveDatabase(filename, db)) { printf("Warning: failed to save database\n"); }
    return 1;
}

int updateStudent(int studentID, DB *db, const char *filename) 
{
    int idx = findIndexByID(db, studentID);
    if (idx == -1) { printf("No such student\n"); return 0; }
    printf("Found: ID %d, Name: %s, Batch: %s, Type: %s\n", db->arr[idx].studentID, db->arr[idx].fullName, db->arr[idx].batch, db->arr[idx].membershipType);
    printf("Enter new batch (or same): ");
    fgets(db->arr[idx].batch, BATCH_LEN, stdin); db->arr[idx].batch[strcspn(db->arr[idx].batch, "\n")] = '\0';
    printf("Enter new membership type (IEEE/ACM): ");
    fgets(db->arr[idx].membershipType, TYPE_LEN, stdin); db->arr[idx].membershipType[strcspn(db->arr[idx].membershipType, "\n")] = '\0';
    if (!saveDatabase(filename, db)) { printf("Warning: failed to save database\n"); }
    return 1;
}

int deleteStudent(int studentID, DB *db, const char *filename) 
{
    int idx = findIndexByID(db, studentID);
    if (idx == -1) { printf("No such student\n"); return 0; }
   
    if ((size_t)idx != db->size - 1) db->arr[idx] = db->arr[db->size - 1];
    db->size--;
    if (!saveDatabase(filename, db)) { printf("Warning: failed to save database\n"); }
    return 1;
}

void displayAll(const DB *db)
 {
 	size_t i;
    printf("\n%-8s %-20s %-10s %-6s %-12s %-12s %-6s\n", "ID", "Name", "Batch", "Type", "RegDate", "DOB", "Interest");
    printf("--------------------------------------------------------------------------------------\n");
    for (i = 0; i < db->size; ++i) {
        const Student *s = &db->arr[i];
        printf("%-8d %-20s %-10s %-6s %-12s %-12s %-6s\n",
               s->studentID, s->fullName, s->batch, s->membershipType, s->registrationDate, s->dob, s->interest);
    }
}

void batchReport(const DB *db)
 {
 	size_t i;
    char batch[BATCH_LEN];
    printf("Enter batch to report (CS/SE/Cyber Security/AI): ");
    fgets(batch, BATCH_LEN, stdin); batch[strcspn(batch, "\n")] = '\0';
    char membership[TYPE_LEN];
    printf("Enter membership filter (IEEE/ACM/Both): ");
    fgets(membership, TYPE_LEN, stdin); membership[strcspn(membership, "\n")] = '\0';
    printf("\nReport:\n");
    printf("%-8s %-20s %-6s\n", "ID", "Name", "Type");
    for (i = 0; i < db->size; ++i) {
        const Student *s = &db->arr[i];
        if (strcmp(s->batch, batch) == 0) {
            if (strcmp(membership, "Both") == 0 || strcmp(s->interest, membership) == 0 || strcmp(s->membershipType, membership) == 0) {
                printf("%-8d %-20s %-6s\n", s->studentID, s->fullName, s->membershipType);
            }
        }
    }
}


Student readStudentFromInput(void) 
{
    Student s;
    printf("Student ID: "); scanf("%d", &s.studentID); getchar();
    printf("Full Name: "); fgets(s.fullName, NAME_LEN, stdin); s.fullName[strcspn(s.fullName, "\n")] = '\0';
    printf("Batch (CS/SE/Cyber Security/AI): "); fgets(s.batch, BATCH_LEN, stdin); s.batch[strcspn(s.batch, "\n")] = '\0';
    printf("Membership Type (IEEE/ACM): "); fgets(s.membershipType, TYPE_LEN, stdin); s.membershipType[strcspn(s.membershipType, "\n")] = '\0';
    printf("Registration Date (YYYY-MM-DD): "); fgets(s.registrationDate, DATE_LEN, stdin); s.registrationDate[strcspn(s.registrationDate, "\n")] = '\0';
    printf("Date of Birth (YYYY-MM-DD): "); fgets(s.dob, DATE_LEN, stdin); s.dob[strcspn(s.dob, "\n")] = '\0';
    printf("Interest (IEEE/ACM/Both): "); fgets(s.interest, sizeof(s.interest), stdin); s.interest[strcspn(s.interest, "\n")] = '\0';
    return s;
}

int main(void)
 {
    const char *filename = "members.dat";
    DB db; initDB(&db);
    if (!loadDatabase(filename, &db)) { printf("Failed to load database\n"); return 1; }
    printf("Loaded %zu records.\n", db.size);

    while (1)
	 {
        printf("\nMenu:\n1) Register new student\n2) Update student\n3) Delete student\n4) View all\n5) Batch report\n6) Exit\nChoice: ");
        int ch;
        if (scanf("%d", &ch) != 1) break;
        getchar();
        if (ch == 1)
		 {
            Student s = readStudentFromInput();
            if (addStudent(&s, &db, filename)) printf("Added.\n");
        }
		 else if (ch == 2) 
		{
            int id;
            printf("Enter student ID to update: "); scanf("%d", &id); getchar();
            updateStudent(id, &db, filename);
        }
		 else if (ch == 3)
		  {
            int id;
            printf("Enter student ID to delete: "); scanf("%d", &id); getchar();
            if (deleteStudent(id, &db, filename)) printf("Deleted (if existed).\n");
        } 
		else if (ch == 4)
		 {
            displayAll(&db);
        }
		 else if (ch == 5)
		  {
            batchReport(&db);
        }
		 else if (ch == 6)
		  {
            if (!saveDatabase(filename, &db)) printf("Warning: failed to save database\n");
            break;
        }
		 else
		  {
            printf("Invalid choice\n");
        }
    }

    freeDB(&db);
    return 0;
}

