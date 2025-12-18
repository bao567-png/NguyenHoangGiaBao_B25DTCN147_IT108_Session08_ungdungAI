#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * @brief Tìm kiếm sinh viên trong mảng dựa trên ID.
 * 
 * @param students Mảng chứa danh sách sinh viên.
 * @param n Số lượng sinh viên hiện có trong mảng.
 * @param searchId ID của sinh viên cần tìm.
 * @return Student* Con trỏ tới sinh viên nếu tìm thấy, ngược lại trả về NULL.
 */
Student* findStudentById(Student students[], int n, int searchId) {
    if (searchId < 0) {
        return NULL; // ID âm không hợp lệ
    }
    for (int i = 0; i < n; i++) {
        if (students[i].id == searchId) {
            return &students[i];
        }
    }
    return NULL; // Không tìm thấy
}

// Hàm in thông tin một sinh viên
void printStudent(Student *s) {
    if (s != NULL) {
        printf("ID: %-5d | Tên: %-20s | Tuổi: %-5d | GPA: %.1f\n", 
               s->id, s->name, s->age, s->gpa);
    } else {
        printf("Sinh viên không tồn tại.\n");
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // Hiển thị tiếng Việt trên Windows
#endif

    // Dữ liệu giả lập (thay vì đọc file để tập trung vào hàm tìm kiếm)
    Student students[3] = {
        {1, "An", 20, 8.0},
        {2, "Bình", 21, 7.5},
        {3, "Cường", 19, 9.0}
    };
    int n = 3;

    printf("--- HỆ THỐNG QUẢN LÝ SINH VIÊN: TEST TÌM KIẾM ---\n\n");

    // Case 1: ID tồn tại
    int testId1 = 2;
    printf("Test Case 1: Tìm ID tồn tại (%d)\n", testId1);
    Student *result1 = findStudentById(students, n, testId1);
    printStudent(result1);

    // Case 2: ID không tồn tại
    int testId2 = 99;
    printf("\nTest Case 2: Tìm ID không tồn tại (%d)\n", testId2);
    Student *result2 = findStudentById(students, n, testId2);
    printStudent(result2);

    // Case 3: ID âm
    int testId3 = -5;
    printf("\nTest Case 3: Tìm ID âm (%d)\n", testId3);
    Student *result3 = findStudentById(students, n, testId3);
    printStudent(result3);

    return 0;
}

