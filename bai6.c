#include <stdio.h>

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * @brief Tính điểm GPA trung bình của toàn bộ danh sách sinh viên.
 * 
 * @param students Mảng chứa danh sách sinh viên.
 * @param n Số lượng sinh viên.
 * @return float Điểm GPA trung bình. Trả về 0 nếu n <= 0.
 */
float calculateAverageGPA(Student students[], int n) {
    if (n <= 0) return 0.0f;
    
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    
    return sum / n;
}

int main() {
    // Tạo 10 sinh viên với GPA khác nhau
    // Tổng GPA cần đạt là 82.5 để trung bình là 8.25
    Student students[10] = {
        {1, "Sinh vien 1", 20, 8.0},
        {2, "Sinh vien 2", 21, 8.5},
        {3, "Sinh vien 3", 19, 7.5},
        {4, "Sinh vien 4", 20, 9.0},
        {5, "Sinh vien 5", 22, 8.0},
        {6, "Sinh vien 6", 21, 8.5},
        {7, "Sinh vien 7", 20, 7.0},
        {8, "Sinh vien 8", 19, 9.5},
        {9, "Sinh vien 9", 20, 8.5},
        {10, "Sinh vien 10", 21, 8.0}
    };
    
    int n = 10;
    
    // Tính toán GPA trung bình
    float average = calculateAverageGPA(students, n);
    
    // In kết quả theo yêu cầu
    printf("GPA trung bình của lớp là: %.2f\n", average);
    
    return 0;
}

