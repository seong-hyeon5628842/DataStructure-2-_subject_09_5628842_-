#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_LINE_LEN 200
#define NUM_TRIALS 1000     // ★제출용 데이터 뽑을 때는 1000으로 변경하세요.

// 1. 학생 구조체 정의
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char gender;
    int korean;
    int english;
    int math;
    int total_score;
} Student;

// 전역 변수: 비교 횟수 카운터
unsigned long long g_comp_count = 0;

// 비교 함수 포인터 타입 정의
typedef int (*CompareFunc)(const Student* a, const Student* b);

// ---------------------------------------------------------
// [1] 데이터 로딩 함수
// ---------------------------------------------------------
Student* load_students(const char* filename, int* out_count) {
    FILE* fp = NULL;
    errno_t err = fopen_s(&fp, filename, "r");

    if (err != 0 || !fp) {
        fprintf(stderr, "파일 열기 실패: %s\n", filename);
        return NULL;
    }

    char line[MAX_LINE_LEN];
    int capacity = 10;
    int count = 0;
    Student* arr = (Student*)malloc(sizeof(Student) * capacity);

    fgets(line, sizeof(line), fp); // 헤더 스킵

    while (fgets(line, sizeof(line), fp)) {
        if (count >= capacity) {
            capacity *= 2;
            Student* temp = (Student*)realloc(arr, sizeof(Student) * capacity);
            if (!temp) { free(arr); fclose(fp); return NULL; }
            arr = temp;
        }

        Student s;
        char* ctx = NULL;

        char* token = strtok_s(line, ",", &ctx);
        if (!token) continue;
        s.id = atoi(token);

        token = strtok_s(NULL, ",", &ctx);
        if (!token) continue;
        strcpy_s(s.name, MAX_NAME_LEN, token);

        token = strtok_s(NULL, ",", &ctx);
        if (!token) continue;
        s.gender = token[0];

        token = strtok_s(NULL, ",", &ctx); s.korean = atoi(token);
        token = strtok_s(NULL, ",", &ctx); s.english = atoi(token);
        token = strtok_s(NULL, ",", &ctx); s.math = atoi(token);

        s.total_score = s.korean + s.english + s.math;

        arr[count++] = s;
    }
    fclose(fp);

    Student* tight = (Student*)realloc(arr, sizeof(Student) * count);
    if (tight) arr = tight;

    *out_count = count;
    return arr;
}

// ---------------------------------------------------------
// [2] 비교 함수들
// ---------------------------------------------------------
int cmp_id_asc(const Student* a, const Student* b) { g_comp_count++; return a->id - b->id; }
int cmp_id_desc(const Student* a, const Student* b) { g_comp_count++; return b->id - a->id; }
int cmp_name_asc(const Student* a, const Student* b) { g_comp_count++; return strcmp(a->name, b->name); }
int cmp_name_desc(const Student* a, const Student* b) { g_comp_count++; return strcmp(b->name, a->name); }
int cmp_gender_asc(const Student* a, const Student* b) { g_comp_count++; return a->gender - b->gender; }

int cmp_score_desc(const Student* a, const Student* b) {
    g_comp_count++;
    if (a->total_score != b->total_score) return b->total_score - a->total_score;
    if (a->korean != b->korean) return b->korean - a->korean;
    if (a->english != b->english) return b->english - a->english;
    return b->math - a->math;
}

// ---------------------------------------------------------
// [3] 정렬 알고리즘 구현
// ---------------------------------------------------------
void swap(Student* a, Student* b) {
    Student temp = *a; *a = *b; *b = temp;
}

// 1. 버블 정렬
void bubble_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (cmp(&arr[j], &arr[j + 1]) > 0) swap(&arr[j], &arr[j + 1]);
        }
    }
}

// 2. 퀵 정렬 (피벗 중앙 선정으로 최적화)
void quick_sort_recursive(Student arr[], int left, int right, CompareFunc cmp) {
    if (left >= right) return;

    int mid = (left + right) / 2;
    swap(&arr[left], &arr[mid]);

    Student pivot = arr[left];
    int i = left + 1;
    int j = right;

    while (i <= j) {
        while (i <= right && cmp(&arr[i], &pivot) <= 0) i++;
        while (j > left && cmp(&arr[j], &pivot) >= 0) j--;
        if (i < j) swap(&arr[i], &arr[j]);
    }
    swap(&arr[left], &arr[j]);

    quick_sort_recursive(arr, left, j - 1, cmp);
    quick_sort_recursive(arr, j + 1, right, cmp);
}
void quick_sort(Student arr[], int n, CompareFunc cmp) {
    quick_sort_recursive(arr, 0, n - 1, cmp);
}

// 3. 병합 정렬
void merge(Student arr[], int left, int mid, int right, CompareFunc cmp) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    Student* L = (Student*)malloc(sizeof(Student) * n1);
    Student* R = (Student*)malloc(sizeof(Student) * n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (cmp(&L[i], &R[j]) <= 0) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L); free(R);
}
void merge_sort_recursive(Student arr[], int left, int right, CompareFunc cmp) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_recursive(arr, left, mid, cmp);
        merge_sort_recursive(arr, mid + 1, right, cmp);
        merge(arr, left, mid, right, cmp);
    }
}
void merge_sort(Student arr[], int n, CompareFunc cmp) {
    merge_sort_recursive(arr, 0, n - 1, cmp);
}

// 4. 셸 정렬
void shell_sort(Student arr[], int n, CompareFunc cmp) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            Student temp = arr[i];
            int j;
            for (j = i; j >= gap && cmp(&arr[j - gap], &temp) > 0; j -= gap)
                arr[j] = arr[j - gap];
            arr[j] = temp;
        }
    }
}

// ---------------------------------------------------------
// [4] 테스트 실행기 (포맷 수정됨)
// ---------------------------------------------------------

typedef void (*SortFunc)(Student[], int, CompareFunc);

void run_test(const char* alg_name, SortFunc sort_func,
    Student* original_data, int n,
    const char* criteria_name, CompareFunc cmp) {

    unsigned long long total_comp = 0;
    clock_t start_time = clock();

    for (int t = 0; t < NUM_TRIALS; t++) {
        Student* temp_arr = (Student*)malloc(sizeof(Student) * n);
        memcpy(temp_arr, original_data, sizeof(Student) * n);

        g_comp_count = 0;
        sort_func(temp_arr, n, cmp);
        total_comp += g_comp_count;

        free(temp_arr);
    }

    clock_t end_time = clock();
    double elapsed = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("[%s] %-15s | 평균 비교: %10llu | 총 시간: %.2f초\n",
        alg_name, criteria_name, total_comp / NUM_TRIALS, elapsed);
}

// ---------------------------------------------------------
// [5] 메인 함수
// ---------------------------------------------------------
int main() {
    int n = 0;
    Student* students = load_students("dataset_id_ascending.csv", &n);

    if (!students) {
        printf("데이터 로딩 실패! 파일명을 확인하거나 파일이 같은 폴더에 있는지 보세요.\n");
        return 1;
    }

    printf(">>> 데이터 로드 완료: %d명 (파일: dataset_id_ascending)\n\n", n);
    // 알림 메시지 삭제됨

    // 1. ID 기준
    printf("=== [실험 1] ID 기준 오름차순 ===\n");
    // run_test("Bubble", bubble_sort, students, n, "ID ASC", cmp_id_asc); 
    run_test("Quick", quick_sort, students, n, "ID ASC", cmp_id_asc);
    run_test("Merge", merge_sort, students, n, "ID ASC", cmp_id_asc);
    run_test("Shell", shell_sort, students, n, "ID ASC", cmp_id_asc);

    // 2. 이름 기준
    printf("\n=== [실험 2] NAME 기준 내림차순 ===\n");
    run_test("Quick", quick_sort, students, n, "NAME DESC", cmp_name_desc);
    run_test("Merge", merge_sort, students, n, "NAME DESC", cmp_name_desc);

    // 3. 성적 기준
    printf("\n=== [실험 3] SCORE 기준 내림차순 (총점->국->영->수) ===\n");
    run_test("Merge", merge_sort, students, n, "SCORE DESC", cmp_score_desc);

    free(students);
    return 0;
}