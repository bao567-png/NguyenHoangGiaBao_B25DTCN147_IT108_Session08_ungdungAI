#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

// Bước 1: Định nghĩa cấu trúc Student để lưu trữ thông tin sinh viên
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * Bước 2: Hàm đọc dữ liệu từ một file bất kỳ do người dùng cung cấp
 * 
 * @param students Mảng chứa danh sách sinh viên sau khi đọc.
 * @param max Số lượng tối đa mảng có thể chứa.
 * @param filename Tên file cần đọc dữ liệu.
 * @return int Số lượng sinh viên thực tế đã đọc được. Trả về -1 nếu không mở được file.
 */
int readClassFile(Student students[], int max, const char *filename) {
    // Mở file ở chế độ đọc ("r")
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1; // Trả về lỗi nếu file không tồn tại hoặc không mở được
    }

    int i = 0;
    // Đọc dữ liệu theo định dạng: ID, Tên (không dấu cách), Tuổi, GPA
    // Lưu ý: Tên ở đây giả định là một từ đơn để dùng fscanf đơn giản
    while (i < max && fscanf(file, "%d %s %d %f", 
                             &students[i].id, 
                             students[i].name, 
                             &students[i].age, 
                             &students[i].gpa) == 4) {
        i++;
    }

    // Luôn đóng file sau khi thao tác xong để giải phóng bộ nhớ hệ thống
    fclose(file);
    return i;
}

int main() {
    // Cấu hình hiển thị tiếng Việt trên Terminal Windows
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    char filename[100];
    Student classList[100];
    int studentCount;

    // Bước 3: Nhận input tên file từ người dùng
    printf("Nhập tên file (ví dụ: classA.txt, classB.txt, classC.txt): ");
    scanf("%s", filename);

    // Bước 4: Gọi hàm đọc file dựa trên tên người dùng đã nhập
    studentCount = readClassFile(classList, 100, filename);

    // Bước 5: Kiểm tra kết quả và hiển thị danh sách
    if (studentCount == -1) {
        printf("Lỗi: Không tìm thấy hoặc không thể mở file '%s'!\n", filename);
    } else if (studentCount == 0) {
        printf("File '%s' trống hoặc sai định dạng dữ liệu.\n", filename);
    } else {
        printf("\nDanh sách sinh viên đọc từ file '%s':\n", filename);
        printf("%-5s %-15s %-5s %-5s\n", "ID", "Họ Tên", "Tuổi", "GPA");
        printf("--------------------------------------\n");
        for (int i = 0; i < studentCount; i++) {
            printf("%-5d %-15s %-5d %.1f\n", 
                   classList[i].id, 
                   classList[i].name, 
                   classList[i].age, 
                   classList[i].gpa);
        }
    }

    return 0;
}

