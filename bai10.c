#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_STUDENTS 100

// ==========================================
// 1. ĐỊNH NGHĨA CẤU TRÚC DỮ LIỆU
// ==========================================
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// ==========================================
// 2. CÁC HÀM CHỨC NĂNG
// ==========================================

/**
 * @brief Nhập danh sách sinh viên từ bàn phím.
 */
int inputStudents(Student students[], int current_n) {
    int n;
    printf("Nhập số lượng sinh viên muốn thêm: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("\nSinh viên thứ %d:\n", current_n + 1);
        printf("ID: "); scanf("%d", &students[current_n].id);
        getchar(); // Xóa bộ nhớ đệm
        printf("Tên: "); fgets(students[current_n].name, 50, stdin);
        students[current_n].name[strcspn(students[current_n].name, "\n")] = 0;
        printf("Tuổi: "); scanf("%d", &students[current_n].age);
        printf("GPA: "); scanf("%f", &students[current_n].gpa);
        current_n++;
    }
    return current_n;
}

/**
 * @brief In danh sách sinh viên ra màn hình.
 */
void displayStudents(Student students[], int n) {
    if (n == 0) {
        printf("\nDanh sách trống!\n");
        return;
    }
    printf("\n%-5s %-20s %-5s %-5s\n", "ID", "Họ Tên", "Tuổi", "GPA");
    printf("--------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.1f\n", 
               students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

/**
 * @brief Ghi danh sách sinh viên vào file txt.
 */
void saveToFile(Student students[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return;
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d %s %d %.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(f);
    printf("Đã lưu dữ liệu vào %s\n", filename);
}

/**
 * @brief Đọc danh sách sinh viên từ file txt.
 */
int readFromFile(Student students[], const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;
    int i = 0;
    while (fscanf(f, "%d %s %d %f", &students[i].id, students[i].name, &students[i].age, &students[i].gpa) == 4) {
        i++;
    }
    fclose(f);
    printf("Đã đọc %d sinh viên từ %s\n", i, filename);
    return i;
}

/**
 * @brief Tìm kiếm sinh viên theo ID.
 */
void searchById(Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            printf("Tìm thấy: %s (GPA: %.1f)\n", students[i].name, students[i].gpa);
            return;
        }
    }
    printf("Không tìm thấy sinh viên có ID %d\n", id);
}

/**
 * @brief Sắp xếp sinh viên theo GPA giảm dần (Bubble Sort).
 */
void sortByGPA(Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].gpa < students[j+1].gpa) {
                Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }
    printf("Đã sắp xếp xong!\n");
}

/**
 * @brief Xóa sinh viên theo ID.
 */
int deleteById(Student students[], int n, int id) {
    int found = -1;
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            found = i;
            break;
        }
    }
    if (found == -1) return n;
    for (int i = found; i < n - 1; i++) students[i] = students[i+1];
    return n - 1;
}

// ==========================================
// 3. CHƯƠNG TRÌNH CHÍNH (MENU)
// ==========================================
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // UTF-8 cho Windows
#endif

    // Khởi tạo 10 sinh viên giả lập để test
    Student students[MAX_STUDENTS] = {
        {1, "An", 20, 8.5}, {2, "Binh", 21, 7.0}, {3, "Chi", 19, 9.2},
        {4, "Dung", 22, 6.8}, {5, "Em", 20, 8.0}, {6, "Giang", 21, 7.5},
        {7, "Hoa", 19, 8.8}, {8, "Hung", 20, 6.5}, {9, "Kiet", 22, 9.5}, {10, "Lan", 21, 8.2}
    };
    int n = 10;
    int choice, id;

    while (1) {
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
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Nhập mới hoàn toàn
                n = 0; 
                n = inputStudents(students, n);
                break;
            case 2: // Hiển thị danh sách
                displayStudents(students, n);
                break;
            case 3: // Ghi dữ liệu ra file txt
                saveToFile(students, n, "students.txt");
                break;
            case 4: // Đọc dữ liệu từ file txt
                n = readFromFile(students, "students.txt");
                break;
            case 5: // Tìm sinh viên theo ID
                printf("Nhập ID cần tìm: "); scanf("%d", &id);
                searchById(students, n, id);
                break;
            case 6: // Sắp xếp giảm dần theo GPA
                sortByGPA(students, n);
                break;
            case 7: // Thêm 1 sinh viên vào danh sách hiện tại
                n = inputStudents(students, n);
                break;
            case 8: // Xóa 1 sinh viên theo ID
                printf("Nhập ID cần xóa: "); scanf("%d", &id);
                n = deleteById(students, n, id);
                break;
            case 0: // Thoát chương trình
                printf("Tạm biệt!\n");
                return 0;
            default:
                printf("Lựa chọn không hợp lệ!\n");
        }
    }
    return 0;
}

