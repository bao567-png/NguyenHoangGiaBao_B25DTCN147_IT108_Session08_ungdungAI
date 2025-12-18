#include <stdio.h>

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm lưu toàn bộ danh sách sinh viên vào file
void saveToFile(Student students[], int size, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Loi: Khong the mo file %s de ghi!\n", filename);
        return;
    }

    // Ghi tiêu đề vào file để dễ quan sát
    fprintf(file, "%-5s %-20s %-5s %-5s\n", "ID", "Ho va Ten", "Tuoi", "GPA");
    fprintf(file, "--------------------------------------------\n");

    for (int i = 0; i < size; i++) {
        fprintf(file, "%-5d %-20s %-5d %-5.2f\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }

    fclose(file);
    printf("\nDa luu toan bo danh sach sinh vien vao file %s thanh cong.\n", filename);
}

int main() {
    // Khởi tạo mảng gồm 3 sinh viên mẫu từ bài 1
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2}
    };

    // Hiển thị danh sách ra màn hình console
    printf("Danh sach sinh vien hien tai:\n");
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Ho va Ten", "Tuoi", "GPA");
    printf("--------------------------------------------\n");

    for (int i = 0; i < 3; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }

    // Gọi hàm lưu toàn bộ danh sách vào file students.txt
    saveToFile(students, 3, "students.txt");

    return 0;
}

