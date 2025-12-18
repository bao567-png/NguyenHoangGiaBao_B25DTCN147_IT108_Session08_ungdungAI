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
 * @brief Sắp xếp danh sách sinh viên theo GPA giảm dần bằng thuật toán Bubble Sort.
 * 
 * @param students Mảng chứa danh sách sinh viên.
 * @param n Số lượng sinh viên.
 */
void sortByGPADescending(Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // So sánh GPA của 2 sinh viên liền kề
            if (students[j].gpa < students[j+1].gpa) {
                // Hoán đổi vị trí nếu GPA phía sau lớn hơn
                Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }
}

// Hàm in danh sách sinh viên
void printStudents(Student students[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // Hiển thị tiếng Việt trên Windows
#endif

    // --- TEST CASE 1: Yêu cầu của Output ---
    printf("--- Test Case 1: Dữ liệu theo yêu cầu Output ---\n");
    Student students1[3] = {
        {1, "An", 20, 8.0},
        {2, "Bình", 21, 7.5},
        {3, "Chi", 19, 9.0}
    };
    sortByGPADescending(students1, 3);
    printf("Danh sách sau khi sắp xếp:\n");
    printStudents(students1, 3);

    // --- TEST CASE 2: GPA bằng nhau ---
    printf("\n--- Test Case 2: GPA bằng nhau ---\n");
    Student students2[2] = {
        {1, "A", 20, 8.0},
        {2, "B", 21, 8.0}
    };
    sortByGPADescending(students2, 2);
    printStudents(students2, 2);

    // --- TEST CASE 3: GPA đang tăng dần (trường hợp xấu nhất của giảm dần) ---
    printf("\n--- Test Case 3: GPA đang tăng dần (ngược) ---\n");
    Student students3[3] = {
        {1, "An", 20, 7.0},
        {2, "Bình", 21, 8.0},
        {3, "Chi", 19, 9.0}
    };
    sortByGPADescending(students3, 3);
    printStudents(students3, 3);

    // --- TEST CASE 4: GPA ngẫu nhiên ---
    printf("\n--- Test Case 4: GPA ngẫu nhiên ---\n");
    Student students4[4] = {
        {1, "A", 20, 5.5},
        {2, "B", 21, 9.2},
        {3, "C", 19, 7.8},
        {4, "D", 20, 8.5}
    };
    sortByGPADescending(students4, 4);
    printStudents(students4, 4);

    return 0;
}

