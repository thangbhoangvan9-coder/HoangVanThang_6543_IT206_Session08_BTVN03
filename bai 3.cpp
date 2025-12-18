#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * Tim kiem sinh vien theo ID.
 *
 * - Neu tim thay: tra ve con tro toi Student trong mang `students`.
 * - Neu khong tim thay (hoac id am): tra ve NULL.
 *
 * @param students  Mang sinh vien dau vao.
 * @param n         So luong phan tu hop le trong mang.
 * @param id        ID can tim (ID < 0 se duoc xem la khong hop le).
 * @return          Con tro toi Student neu tim thay, nguoc lai NULL.
 */
static const Student* findStudentById(const Student students[], int n, int id) {
    if (!students || n <= 0) return NULL;
    if (id < 0) return NULL;

    for (int i = 0; i < n; i++) {
        if (students[i].id == id) return &students[i];
    }
    return NULL;
}

#ifdef STUDENT_MANAGER_TEST
static void runFindStudentByIdTests(void) {
    Student students[] = {
        {1001, "Nguyen Van An", 19, 3.45f},
        {1002, "Tran Thi Binh", 20, 3.80f},
        {1003, "Le Quang Huy", 18, 3.15f},
    };
    const int n = (int)(sizeof(students) / sizeof(students[0]));

    // Test 1: ID ton tai
    {
        const Student *s = findStudentById(students, n, 1002);
        assert(s != NULL);
        assert(s->id == 1002);
        assert(strcmp(s->name, "Tran Thi Binh") == 0);
    }

    // Test 2: ID khong ton tai
    {
        const Student *s = findStudentById(students, n, 9999);
        assert(s == NULL);
    }

    // Test 3: ID am
    {
        const Student *s = findStudentById(students, n, -1);
        assert(s == NULL);
    }

    printf("[OK] findStudentById tests passed.\n");
}
#endif

static void printStudents(const Student students[], int n) {
    printf("+------+------------------------------+-----+------+\n");
    printf("| %-4s | %-28s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    printf("+------+------------------------------+-----+------+\n");

    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-28s | %-3d | %4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("+------+------------------------------+-----+------+\n");
}

// Luu toan bo danh sach sinh vien vao file students.txt
static int saveToFile(const Student students[], int n) {
    FILE *f = fopen("students.txt", "w");
    if (!f) return 0;

    fprintf(f, "+------+------------------------------+-----+------+\n");
    fprintf(f, "| %-4s | %-28s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    fprintf(f, "+------+------------------------------+-----+------+\n");

    for (int i = 0; i < n; i++) {
        fprintf(f, "| %-4d | %-28s | %-3d | %4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fprintf(f, "+------+------------------------------+-----+------+\n");
    fclose(f);
    return 1;
}

static void readLine(char *buf, int bufSize) {
    if (!fgets(buf, bufSize, stdin)) {
        buf[0] = '\0';
        return;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
}

static void inputStudent(Student *s, int index) {
    printf("Nhap thong tin sinh vien thu %d:\n", index + 1);

    printf("  ID: ");
    scanf("%d", &s->id);
    getchar();

    printf("  Name: ");
    readLine(s->name, (int)sizeof(s->name));

    printf("  Age: ");
    scanf("%d", &s->age);

    printf("  GPA: ");
    scanf("%f", &s->gpa);
    getchar();
}

int main(void) {
#ifdef STUDENT_MANAGER_TEST
    runFindStudentByIdTests();
    return 0;
#endif

    const int MAX = 100;
    Student students[MAX];
    int n;

    do {
        printf("Nhap so luong sinh vien (1..100): ");
        if (scanf("%d", &n) != 1) return 0;
        getchar();
    } while (n < 1 || n > MAX);

    for (int i = 0; i < n; i++) {
        inputStudent(&students[i], i);
    }

    printf("\nDANH SACH SINH VIEN:\n");
    printStudents(students, n);

    if (saveToFile(students, n)) {
        printf("Da luu danh sach vao file students.txt\n");
    } else {
        printf("Khong the mo file students.txt de ghi.\n");
    }

    return 0;
}
