#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 5

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm nhập danh sách sinh viên
int inputStudents(Student students[], int max) {
    int n;
    printf("Nhap so luong sinh vien (toi da %d): ", max);
    scanf("%d", &n);
    if (n > max) n = max;

    for (int i = 0; i < n; i++) {
        printf("\nNhap thong tin sinh vien thu %d:\n", i + 1);
        printf("ID: ");
        scanf("%d", &students[i].id);
        
        // Xóa bộ nhớ đệm trước khi nhập chuỗi
        getchar(); 
        printf("Name: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = 0; // Xóa ký tự xuống dòng

        printf("Age: ");
        scanf("%d", &students[i].age);
        printf("GPA: ");
        scanf("%f", &students[i].gpa);
    }
    return n;
}

// Hàm in danh sách sinh viên
void displayStudents(Student students[], int n) {
    if (n == 0) {
        printf("\nDanh sach trong.\n");
        return;
    }
    printf("\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("--------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.1f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
}

int main() {
    Student students[MAX_STUDENTS];
    int n;

    // Nhập dữ liệu
    n = inputStudents(students, MAX_STUDENTS);

    // Xuất dữ liệu
    displayStudents(students, n);

    return 0;
}
