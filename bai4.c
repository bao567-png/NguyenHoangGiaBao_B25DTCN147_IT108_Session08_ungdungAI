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

// Hàm đọc danh sách sinh viên từ file
int readFromFile(Student students[], int max, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Loi: Khong the mo file %s de doc!\n", filename);
        return 0;
    }

    char buffer[256];
    // Bỏ qua 2 dòng đầu tiên (Tiêu đề và đường gạch ngang)
    if (fgets(buffer, sizeof(buffer), file) == NULL) return 0;
    if (fgets(buffer, sizeof(buffer), file) == NULL) return 0;

    int i = 0;
    // Đọc từng dòng dữ liệu: ID, Tên (đọc theo độ rộng), Tuổi, GPA
    while (i < max && fgets(buffer, sizeof(buffer), file)) {
        // Kiểm tra nếu dòng trống
        if (strlen(buffer) < 5) continue;

        // Sử dụng sscanf để tách dữ liệu từ dòng đã đọc
        // Định dạng %-5d %-20[^\n]... là để khớp với định dạng ghi ở bài 1
        // Nhưng ở đây ta dùng định dạng linh hoạt hơn
        char name_part[51];
        if (sscanf(buffer, "%d", &students[i].id) == 1) {
            // Tìm vị trí bắt đầu của tên (sau ID)
            char *ptr = buffer;
            while (*ptr && (*ptr == ' ' || (*ptr >= '0' && *ptr <= '9'))) ptr++;
            
            // Đọc tên cho đến khi gặp 2 khoảng trắng liên tiếp hoặc số tuổi
            // Để đơn giản, ta giả định format cột: ID(5) Name(20) Age(5) GPA(5)
            // Hoặc đơn giản là đọc phần còn lại và parse
            
            // Cách đơn giản nhất cho format cố định:
            sscanf(buffer, "%d %[^0-9] %d %f", 
                   &students[i].id, 
                   name_part, 
                   &students[i].age, 
                   &students[i].gpa);
            
            // Trim khoảng trắng thừa của tên
            char *end = name_part + strlen(name_part) - 1;
            while(end > name_part && (*end == ' ' || *end == '\t')) *end-- = '\0';
            strcpy(students[i].name, name_part);
            
            i++;
        }
    }

    fclose(file);
    return i;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // Hiển thị tiếng Việt trên Windows
#endif

    Student students[100];
    int n;

    // Gọi hàm đọc từ file
    n = readFromFile(students, 100, "students.txt");

    if (n > 0) {
        printf("Danh sách đọc từ file:\n");
        for (int i = 0; i < n; i++) {
            printf("%d %-20s %d %.1f\n", 
                   students[i].id, 
                   students[i].name, 
                   students[i].age, 
                   students[i].gpa);
        }
    } else {
        printf("Khong co du lieu hoac loi doc file (Kiem tra file students.txt co dung format khong).\n");
    }

    return 0;
}

