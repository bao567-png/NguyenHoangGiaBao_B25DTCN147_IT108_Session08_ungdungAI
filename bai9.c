#include <stdio.h>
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
 * @brief Thêm một sinh viên mới vào danh sách.
 * 
 * Kiểm tra xem ID có bị trùng lặp không trước khi thêm.
 * 
 * @param students Mảng chứa danh sách sinh viên.
 * @param n Con trỏ tới số lượng sinh viên hiện tại (sẽ tăng lên nếu thêm thành công).
 * @param max Số lượng tối đa mảng có thể chứa.
 * @param newStudent Cấu trúc Student chứa thông tin sinh viên mới.
 * @return int Trả về 1 nếu thêm thành công, 0 nếu trùng ID hoặc mảng đầy.
 */
int addStudent(Student students[], int *n, int max, Student newStudent) {
    // Kiểm tra trùng ID
    for (int i = 0; i < *n; i++) {
        if (students[i].id == newStudent.id) {
            printf("Lỗi: ID %d đã tồn tại!\n", newStudent.id);
            return 0;
        }
    }

    // Kiểm tra mảng đầy
    if (*n >= max) {
        printf("Lỗi: Danh sách sinh viên đã đầy!\n");
        return 0;
    }

    // Thêm sinh viên vào cuối mảng
    students[*n] = newStudent;
    (*n)++;
    return 1;
}

/**
 * @brief Xóa sinh viên khỏi danh sách theo ID.
 * 
 * Tìm kiếm ID, nếu thấy sẽ thực hiện xóa bằng cách dồn các phần tử phía sau lên.
 * 
 * @param students Mảng chứa danh sách sinh viên.
 * @param n Con trỏ tới số lượng sinh viên hiện tại (sẽ giảm xuống nếu xóa thành công).
 * @param id ID của sinh viên cần xóa.
 * @return int Trả về 1 nếu xóa thành công, 0 nếu không tìm thấy ID.
 */
int deleteStudentById(Student students[], int *n, int id) {
    int foundIndex = -1;
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Lỗi: Không tìm thấy sinh viên có ID %d để xóa!\n", id);
        return 0;
    }

    // Dồn các phần tử phía sau lên để lấp chỗ trống
    for (int i = foundIndex; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }

    (*n)--;
    return 1;
}

// Hàm in danh sách sinh viên
void displayStudents(Student students[], int n) {
    printf("\nDanh sách sinh viên hiện tại:\n");
    if (n == 0) {
        printf("(Trống)\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("%d %-15s %d %.1f\n", 
               students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // Hiển thị tiếng Việt trên Windows
#endif

    Student students[100] = {
        {1, "An", 20, 8.0},
        {2, "Bình", 21, 7.5},
        {3, "Chi", 19, 9.0}
    };
    int n = 3;

    printf("--- BAN ĐẦU ---");
    displayStudents(students, n);

    // --- TEST CASE 1: Thêm sinh viên mới ---
    printf("\n--- Thêm sinh viên: 4 Dũng 22 6.5 ---");
    Student s4 = {4, "Dũng", 22, 6.5};
    addStudent(students, &n, 100, s4);

    // --- TEST CASE 2: Thêm trùng ID (Lỗi) ---
    printf("\n--- Test: Thêm trùng ID 1 ---");
    Student s_dup = {1, "Sao Chep", 20, 5.0};
    addStudent(students, &n, 100, s_dup);

    // --- TEST CASE 3: Xóa sinh viên ID 2 ---
    printf("\n--- Xóa sinh viên ID: 2 ---");
    deleteStudentById(students, &n, 2);

    // --- TEST CASE 4: Xóa sinh viên không tồn tại (Lỗi) ---
    printf("\n--- Test: Xóa ID không tồn tại 99 ---");
    deleteStudentById(students, &n, 99);

    // --- KẾT QUẢ CUỐI CÙNG ---
    printf("\n--- KẾT QUẢ CUỐI CÙNG ---");
    printf("\nDanh sách sau khi chỉnh sửa:");
    displayStudents(students, n);

    return 0;
}

