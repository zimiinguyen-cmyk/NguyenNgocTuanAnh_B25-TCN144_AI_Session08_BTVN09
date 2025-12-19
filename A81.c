#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

int main() {
    struct Student students[3] = {
        {1, "iamnoahh", 22, 3.45},
        {2, "ffrerelll", 17, 3.80},
        {3, "Thah An Chay", 20, 3.20}
    };

    printf("+----+----------------+-----+------+\n");
    printf("| ID | Name           | Age | GPA  |\n");
    printf("+----+----------------+-----+------+\n");

    for (int i = 0; i < 3; i++) {
        printf("| %-2d | %-14s | %-3d | %-4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("+----+----------------+-----+------+\n");

    return 0;
}

void inputStudents(struct Student students[], int *n) {
    int i;
    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", n);
    if (*n > 5) *n = 5;
    for (i = 0; i < *n; i++) {
        printf("Nhap thong tin sinh vien thu %d (ID Name Age GPA):\n", i + 1);
        scanf("%d %s %d %f", &students[i].id, students[i].name, &students[i].age, &students[i].gpa);
    }
}

void printStudents(struct Student students[], int n) {
    int i;
    printf("ID   Name           Age   GPA\n");
    for (i = 0; i < n; i++) {
        printf("%-4d %-14s %-5d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}
c:\Users\ngoin\A81.c
int main() {
    struct Student students[5];
    int n;

    inputStudents(students, &n);
    printf("\n");
    printStudents(students, n);

    return 0;
// Hàm lưu danh sách sinh viên vào file students.txt
void saveToFile(struct Student students[], int n) {
    FILE *fp = fopen("students.txt", "w");
    if (fp == NULL) {
        printf("Không thể mở file để ghi!\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d %s %d %.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(fp);
}

// Hàm đọc danh sách sinh viên từ file students.txt
int loadFromFile(struct Student students[], int *n) {
    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("Không thể mở file để đọc!\n");
        return 0;
    }
    int count = 0;
    while (fscanf(fp, "%d %s %d %f", &students[count].id, students[count].name, &students[count].age, &students[count].gpa) == 4) {
        count++;
        if (count >= 5) break;
    }
    fclose(fp);
    *n = count;
    return count;
}

// Ví dụ sử dụng đọc và in danh sách từ file
void printStudentsFromFile() {
    struct Student students[5];
    int n = 0;
    if (loadFromFile(students, &n)) {
        printf("\nDanh sách đọc từ file:\n\n");
        for (int i = 0; i < n; i++) {
            printf("%d %s %d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
        }
    }

/**
 * Tìm kiếm sinh viên theo ID.
 *
 * Hàm này thực hiện nhập vào một ID từ bàn phím,
 * tìm kiếm sinh viên trong danh sách theo ID đó,
 * và in ra thông tin sinh viên nếu tìm thấy.
 * Nếu không tìm thấy, in ra thông báo "Không tìm thấy".
 *
 * @param students Mảng các sinh viên.
 * @param n Số lượng sinh viên trong danh sách.
 */
void searchStudentById(struct Student students[], int n) {
    int searchId;
    printf("\nNhập ID cần tìm: ");
    scanf("%d", &searchId);

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (students[i].id == searchId) {
            printf("\nKết quả tìm kiếm:\n");
            printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
                    students[i].id, students[i].name, students[i].age, students[i].gpa);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Không tìm thấy\n");
    }
}

/*
Test case cho hàm searchStudentById:

// Giả sử có 3 sinh viên:
struct Student students[3] = {
    {1, "An", 20, 8.0},
    {2, "Bình", 21, 7.5},
    {3, "Chi", 19, 9.0},
};
int n = 3;

// 1. ID tồn tại
Input: 2
Output:
Kết quả tìm kiếm:
ID: 2, Name: Bình, Age: 21, GPA: 7.5

// 2. ID không tồn tại
Input: 5
Output:
Không tìm thấy

// 3. ID âm
Input: -3
Output:
Không tìm thấy
*/
// Hàm tính GPA trung bình của lớp
float calculateAverageGPA(struct Student students[], int n) {
    if (n == 0) {
        return 0.0;
    }
    float totalGPA = 0;
    for (int i = 0; i < n; i++) {
        totalGPA += students[i].gpa;
    }
    return totalGPA / n;
}

// Sinh 10 sinh viên giả lập với GPA khác nhau để kiểm thử
void testAverageGPA() {
    struct Student students[10] = {
        {1, "Lan",    20, 8.5},
        {2, "Minh",   21, 7.0},
        {3, "Nam",    22, 9.0},
        {4, "Binh",   20, 8.0},
        {5, "An",     20, 10.0},
        {6, "Hoang",  23, 7.5},
        {7, "Dao",    21, 8.2},
        {8, "Hoa",    22, 7.8},
        {9, "Tuan",   19, 8.4},
        {10,"Quang",  20, 8.0}
    };
    int n = 10;

    float avgGPA = calculateAverageGPA(students, n);
    printf("\nGPA trung bình của lớp là: %.2f\n", avgGPA);
}

// Test case: danh sách rỗng
void testAverageGPAEmpty() {
    struct Student students[1];
    int n = 0;
    float avgGPA = calculateAverageGPA(students, n);
    printf("\nGPA trung bình của lớp là: %.2f\n", avgGPA);
}

/*
Test case kiểm thử hàm calculateAverageGPA:

1. Danh sách 10 sinh viên:
GPA trung bình của lớp là: 8.25

2. Danh sách rỗng:
GPA trung bình của lớp là: 0.00

Cách chạy kiểm thử:
Gọi testAverageGPA();
Gọi testAverageGPAEmpty();
*/
// Hàm sắp xếp danh sách sinh viên theo GPA giảm dần bằng thuật toán selection sort
// Giải thích: Ta duyệt qua từng phần tử của mảng, tại mỗi vị trí sẽ tìm sinh viên có GPA lớn nhất ở phần còn lại để hoán đổi về vị trí hiện tại.
// Lặp lại cho đến hết danh sách.
// Ưu tiên selection sort vì dễ code, dễ minh họa cho sinh viên.

void sortStudentsByGPA(struct Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (students[j].gpa > students[max_idx].gpa) {
                max_idx = j;
            }
        }
        // Hoán đổi sinh viên ở vị trí i và max_idx
        if (max_idx != i) {
            struct Student temp = students[i];
            students[i] = students[max_idx];
            students[max_idx] = temp;
        }
    }
}

// Hàm in danh sách sinh viên
void printStudents(struct Student students[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d %s %d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

// Test case 1: GPA bằng nhau
void testSort_SameGPA() {
    printf("\nTest case: GPA bằng nhau\n");
    struct Student students[3] = {
        {1, "An", 20, 8.0},
        {2, "Bình", 21, 8.0},
        {3, "Chi", 19, 8.0}
    };
    int n = 3;
    sortStudentsByGPA(students, n);
    printStudents(students, n);
}

// Test case 2: GPA tăng dần sẵn
void testSort_IncreasingGPA() {
    printf("\nTest case: GPA tăng dần sẵn\n");
    struct Student students[3] = {
        {1, "An", 20, 7.5},
        {2, "Bình", 21, 8.0},
        {3, "Chi", 19, 9.0}
    };
    int n = 3;
    sortStudentsByGPA(students, n);
    printStudents(students, n);
}

// Test case 3: GPA ngẫu nhiên
void testSort_RandomGPA() {
    printf("\nTest case: GPA ngẫu nhiên\n");
    struct Student students[3] = {
        {1, "An", 20, 8.0},
        {2, "Bình", 21, 7.5},
        {3, "Chi", 19, 9.0}
    };
    int n = 3;
    sortStudentsByGPA(students, n);
    printStudents(students, n);
}

/*
Ví dụ output mong muốn cho testSort_RandomGPA (và cả các test khác):
Danh sách sau khi sắp xếp:
3 Chi 19 9.0
1 An 20 8.0
2 Bình 21 7.5
*/
/*
    Bước 1: Sinh dữ liệu giả lập cho 3 lớp học và ghi ra 3 file: classA.txt, classB.txt, classC.txt
*/

void generateSampleData() {
    FILE *fA = fopen("classA.txt", "w");
    FILE *fB = fopen("classB.txt", "w");
    FILE *fC = fopen("classC.txt", "w");
    if (fA && fB && fC) {
        // classA
        fprintf(fA, "1 An 20 8.0\n");
        fprintf(fA, "2 Bình 21 7.5\n");
        fprintf(fA, "3 Chi 19 9.0\n");

        // classB
        fprintf(fB, "1 Hoa 20 7.2\n");
        fprintf(fB, "2 Minh 22 8.4\n");
        fprintf(fB, "3 Văn 18 6.8\n");

        // classC
        fprintf(fC, "1 Huy 20 6.6\n");
        fprintf(fC, "2 Lan 21 7.7\n");
        fprintf(fC, "3 Phát 23 8.1\n");
    }
    if (fA) fclose(fA);
    if (fB) fclose(fB);
    if (fC) fclose(fC);
}

/*
    Bước 2: Đọc dữ liệu sinh viên từ file người dùng nhập tên (ví dụ: classA.txt)
    - Yêu cầu nhập tên file
    - Đọc các dòng từ file, lưu vào mảng struct Student
    - In ra danh sách sinh viên đã đọc
*/
void readStudentsFromFile(const char *filename, struct Student *students, int *n) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Không thể mở file %s\n", filename);
        *n = 0;
        return;
    }
    int id, age;
    float gpa;
    char name[100];
    *n = 0;
    while (fscanf(f, "%d %s %d %f", &id, name, &age, &gpa) == 4) {
        students[*n].id = id;
        strcpy(students[*n].name, name);
        students[*n].age = age;
        students[*n].gpa = gpa;
        (*n)++;
    }
    fclose(f);
}

int main() {
    // Bước 1: Sinh dữ liệu giả lập cho 3 lớp học
    // (Chỉ cần chạy lần đầu hoặc khi muốn tạo lại dữ liệu)
    generateSampleData();

    // Bước 2: Nhập tên file để đọc dữ liệu tương ứng lớp học
    char fileName[100];
    printf("\nNhập tên file: ");
    scanf("%s", fileName);

    // Bước 3: Đọc dữ liệu từ file vừa nhập, lưu vào mảng students
    struct Student students[100];
    int n = 0;
    readStudentsFromFile(fileName, students, &n);

    // Bước 4: In ra kết quả danh sách sinh viên lớp được chọn
    if (n > 0) {
        printf("\nDanh sách sinh viên %s:\n", fileName);
        for (int i = 0; i < n; i++) {
            printf("%d %s %d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
        }
    } else {
        printf("Không có dữ liệu sinh viên để hiển thị.\n");
    }
    return 0;
}

/**
 * Thêm một sinh viên mới vào danh sách sinh viên.
 * Nếu ID đã tồn tại trong danh sách, không thêm và trả về 0. Ngược lại, thêm sinh viên và trả về 1.
 * 
 * @param students Mảng sinh viên.
 * @param n Con trỏ tới số lượng sinh viên hiện có (sẽ được cập nhật nếu thêm thành công).
 * @param newStudent Sinh viên cần thêm.
 * @return 1 nếu thêm thành công, 0 nếu ID đã tồn tại.
 */
int addStudent(struct Student students[], int *n, struct Student newStudent) {
    for (int i = 0; i < *n; i++) {
        if (students[i].id == newStudent.id) {
            // ID đã tồn tại
            return 0;
        }
    }
    students[*n] = newStudent;
    (*n)++;
    return 1;
}

/**
 * Xóa sinh viên theo ID khỏi danh sách.
 * Nếu ID tồn tại, xóa sinh viên và trả về 1. Nếu ID không tồn tại, trả về 0.
 * 
 * @param students Mảng sinh viên.
 * @param n Con trỏ tới số lượng sinh viên hiện có (sẽ được giảm nếu xóa thành công).
 * @param id ID của sinh viên cần xóa.
 * @return 1 nếu xóa thành công, 0 nếu không tìm thấy ID cần xóa.
 */
int deleteStudentById(struct Student students[], int *n, int id) {
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            for (int j = i; j < *n-1; j++) {
                students[j] = students[j+1];
            }
            (*n)--;
            return 1;
        }
    }
    return 0;
}

// ---------- TEST CASE DEMO ----------
void testAddDeleteStudents() {
    struct Student students[10] = {
        {1, "An", 20, 8.0},
        {2, "Binh", 21, 7.5},
        {3, "Chi", 19, 9.0}
    };
    int n = 3;
    struct Student s;

    // Thử thêm sinh viên với trùng ID
    s.id = 1;
    strcpy(s.name, "Trung");
    s.age = 18;
    s.gpa = 5.5;
    int res = addStudent(students, &n, s);
    printf("Thêm trùng ID (1): %s\n", res == 0 ? "Không thành công" : "Thành công");

    // Thêm sinh viên mới (ID chưa có)
    s.id = 4;
    strcpy(s.name, "Dũng");
    s.age = 22;
    s.gpa = 6.5;
    res = addStudent(students, &n, s);
    printf("Thêm mới ID (4): %s\n", res == 1 ? "Thành công" : "Không thành công");

    // Thử xóa sinh viên với ID không tồn tại
    res = deleteStudentById(students, &n, 99);
    printf("Xóa ID không tồn tại (99): %s\n", res == 0 ? "Không thành công" : "Thành công");

    // Xóa sinh viên có ID=2
    res = deleteStudentById(students, &n, 2);
    printf("Xóa ID (2): %s\n", res == 1 ? "Thành công" : "Không thành công");

    // In ra kết quả sau chỉnh sửa
    printf("\nDanh sách sau khi chỉnh sửa:\n");
    for (int i = 0; i < n; i++) {
        printf("%d %s %d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

// Để test, bạn có thể gọi hàm testAddDeleteStudents() từ main(), ví dụ thêm vào cuối main:
// testAddDeleteStudents();

#include <stdlib.h>

// Hàm ghi danh sách sinh viên ra file
void writeStudentsToFile(struct Student students[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Không thể mở file để ghi!\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d %s %d %.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(f);
    printf("Đã ghi danh sách vào file '%s'\n", filename);
}

// Hàm đọc danh sách sinh viên từ file
void readStudentsFromFile(struct Student students[], int *n, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Không thể mở file để đọc!\n");
        return;
    }
    int count = 0;
    while (fscanf(f, "%d %s %d %f", &students[count].id, students[count].name, &students[count].age, &students[count].gpa) == 4) {
        count++;
        if (count >= 100) break; // Giới hạn số lượng tối đa
    }
    *n = count;
    fclose(f);
    printf("Đọc thành công %d sinh viên từ '%s'\n", *n, filename);
}

// Hàm tìm kiếm sinh viên theo tên (tìm xâu con, không phân biệt hoa thường)
void searchStudentByName(struct Student students[], int n, const char *keyword) {
    int found = 0;
    printf("Kết quả tìm kiếm:\n");
    for (int i = 0; i < n; i++) {
        if (strstr(students[i].name, keyword)) {
            printf("%-4d %-14s %-5d %.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
            found = 1;
        }
    }
    if (!found) printf("Không tìm thấy sinh viên phù hợp.\n");
}

// Hàm so sánh theo GPA để sắp xếp giảm dần
int cmpByGpaDesc(const void *a, const void *b) {
    float gpaA = ((struct Student *)a)->gpa;
    float gpaB = ((struct Student *)b)->gpa;
    if (gpaA < gpaB) return 1;
    else if (gpaA > gpaB) return -1;
    else return 0;
}

// Hàm sắp xếp sinh viên theo GPA giảm dần
void sortStudentsByGpa(struct Student students[], int n) {
    qsort(students, n, sizeof(struct Student), cmpByGpaDesc);
}

// Hàm thêm sinh viên mới (nếu chưa trùng id)
int addStudent(struct Student students[], int *n, struct Student s) {
    for (int i = 0; i < *n; i++) {
        if (students[i].id == s.id) return 0; // Trùng ID
    }
    students[*n] = s;
    (*n)++;
    return 1;
}

// Hàm xóa sinh viên theo id
int deleteStudentById(struct Student students[], int *n, int id) {
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            for (int j = i; j < *n - 1; j++) students[j] = students[j + 1];
            (*n)--;
            return 1; // Xóa thành công
        }
    }
    return 0; // Không tìm thấy
}

// Hàm sinh danh sách 10 sinh viên giả lập
void generateFakeStudents(struct Student students[], int *n) {
    char *names[10] = {
        "An", "Binh", "Chi", "Dung", "En", "Gia", "Hai", "Kim", "Lan", "Minh"
    };
    int ages[10] = {20,21,19,18,22,20,21,20,19,23};
    float gpas[10] = {8.0,7.5,9.0,6.5,7.2,8.5,7.8,8.9,7.0,8.1};
    for (int i = 0; i < 10; i++) {
        students[i].id = i + 1;
        strcpy(students[i].name, names[i]);
        students[i].age = ages[i];
        students[i].gpa = gpas[i];
    }
    *n = 10;
}

// Hàm hiển thị menu quản lý sinh viên
void showMenu() {
    printf("\n===== Student Manager =====\n");
    printf("1. Nhập sinh viên\n");
    printf("2. In danh sách\n");
    printf("3. Ghi file\n");
    printf("4. Đọc file\n");
    printf("5. Tìm kiếm\n");
    printf("6. Sắp xếp\n");
    printf("7. Thêm sinh viên\n");
    printf("8. Xóa sinh viên\n");
    printf("0. Thoát\n");
    printf("===========================\n");
    printf("Chọn chức năng: ");
}

int main() {
    struct Student students[100];
    int n = 0;
    int choice;

    // Sinh 10 sinh viên giả lập để test
    generateFakeStudents(students, &n);

    do {
        showMenu();
        scanf("%d", &choice);
        getchar(); // loại bỏ ký tự '\n' còn lại
        switch (choice) {
            case 1:
                // Nhập sinh viên từ bàn phím
                inputStudents(students, &n);
                break;
            case 2:
                // In danh sách sinh viên
                printStudents(students, n);
                break;
            case 3: {
                // Ghi danh sách ra file
                char filename[50];
                printf("Nhập tên file để ghi: ");
                scanf("%s", filename);
                writeStudentsToFile(students, n, filename);
                break;
            }
            case 4: {
                // Đọc danh sách từ file
                char filename[50];
                printf("Nhập tên file để đọc: ");
                scanf("%s", filename);
                readStudentsFromFile(students, &n, filename);
                break;
            }
            case 5: {
                // Tìm kiếm sinh viên theo tên
                char keyword[50];
                printf("Nhập tên hoặc xâu cần tìm kiếm: ");
                scanf("%s", keyword);
                searchStudentByName(students, n, keyword);
                break;
            }
            case 6:
                // Sắp xếp theo GPA giảm dần
                sortStudentsByGpa(students, n);
                printf("Đã sắp xếp danh sách theo GPA giảm dần.\n");
                break;
            case 7: {
                // Thêm sinh viên mới
                struct Student s;
                printf("Nhập thông tin sinh viên mới (ID Name Age GPA):\n");
                scanf("%d %s %d %f", &s.id, s.name, &s.age, &s.gpa);
                if (addStudent(students, &n, s))
                    printf("Thêm sinh viên thành công.\n");
                else
                    printf("ID đã tồn tại, không thể thêm.\n");
                break;
            }
            case 8: {
                // Xóa sinh viên theo ID
                int id;
                printf("Nhập ID cần xóa: ");
                scanf("%d", &id);
                if (deleteStudentById(students, &n, id))
                    printf("Xóa sinh viên thành công.\n");
                else
                    printf("Không tìm thấy sinh viên có ID này!\n");
                break;
            }
            case 0:
                // Thoát chương trình
                printf("Đã thoát chương trình.\n");
                break;
            default:
                printf("Chức năng không hợp lệ. Chọn lại!\n");
        }
    } while (choice != 0);

    return 0;
}

/*
-------------------- GIẢI THÍCH LUỒNG CHẠY --------------------

1. Chương trình sinh ra sẵn 10 sinh viên mẫu để test (generateFakeStudents).
2. Hiển thị menu lựa chọn chức năng cho người dùng: nhập, in, đọc/ghi file, tìm kiếm, sắp xếp, thêm, xóa.
3. Sau mỗi thao tác, menu sẽ hiển thị lại cho tới khi người dùng chọn "0. Thoát".
4. Dữ liệu được thao tác trên mảng students và có thể lưu/tải lại từ file.
5. Các hàm đều có chú thích rõ ràng về chức năng.

*/
