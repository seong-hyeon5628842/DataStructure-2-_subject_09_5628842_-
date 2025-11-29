#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_LINE_LEN 200
#define NUM_TRIALS 1000     // ★제출용: 1000회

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

unsigned long long g_comp_count = 0;

typedef int (*CompareFunc)(const Student* a, const Student* b);

// ---------------------------------------------------------
// [1] 데이터 로딩 함수 (공통)
// ---------------------------------------------------------
Student* load_students(const char* filename, int* out_count) {
    FILE* fp = NULL;
    errno_t err = fopen_s(&fp, filename, "r");

    if (err != 0 || !fp) {
        fprintf(stderr, "파일 열기 실패: %s\n", filename);
        return NULL;
    }

    char line[MAX_LINE_LEN];
    int capacity = 2000;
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
        char* token = strtok_s(line, ",", &ctx); if (!token) continue; s.id = atoi(token);
        token = strtok_s(NULL, ",", &ctx); if (!token) continue; strcpy_s(s.name, MAX_NAME_LEN, token);
        token = strtok_s(NULL, ",", &ctx); if (!token) continue; s.gender = token[0];
        token = strtok_s(NULL, ",", &ctx); s.korean = atoi(token);
        token = strtok_s(NULL, ",", &ctx); s.english = atoi(token);
        token = strtok_s(NULL, ",", &ctx); s.math = atoi(token);
        s.total_score = s.korean + s.english + s.math;
        arr[count++] = s;
    }
    fclose(fp);
    *out_count = count;
    return arr;
}

// ---------------------------------------------------------
// [2] 비교 함수들 (공통)
// ---------------------------------------------------------
int cmp_id_asc(const Student* a, const Student* b) {
    if (!a || !b) return 0; g_comp_count++; return a->id - b->id;
}
int cmp_id_desc(const Student* a, const Student* b) {
    if (!a || !b) return 0; g_comp_count++; return b->id - a->id;
}
int cmp_name_asc(const Student* a, const Student* b) {
    if (!a || !b) return 0; g_comp_count++; return strcmp(a->name, b->name);
}
int cmp_name_desc(const Student* a, const Student* b) {
    if (!a || !b) return 0; g_comp_count++; return strcmp(b->name, a->name);
}
int cmp_gender_asc(const Student* a, const Student* b) {
    if (!a || !b) return 0; g_comp_count++; return a->gender - b->gender;
}
int cmp_score_desc(const Student* a, const Student* b) {
    if (!a || !b) return 0; g_comp_count++;
    if (a->total_score != b->total_score) return b->total_score - a->total_score;
    if (a->korean != b->korean) return b->korean - a->korean;
    if (a->english != b->english) return b->english - a->english;
    return b->math - a->math;
}

void swap(Student* a, Student* b) {
    Student temp = *a; *a = *b; *b = temp;
}

// ---------------------------------------------------------
// [3] 정렬 알고리즘 (기본 버전 - Unoptimized)
// ---------------------------------------------------------

// 1,2,3. 기본 O(N^2) 정렬들
void bubble_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (cmp(&arr[j], &arr[j + 1]) > 0) swap(&arr[j], &arr[j + 1]);
}
void selection_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (cmp(&arr[j], &arr[min_idx]) < 0) min_idx = j;
        if (min_idx != i) swap(&arr[i], &arr[min_idx]);
    }
}
void insertion_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;
        while (j >= 0 && cmp(&arr[j], &key) > 0) {
            arr[j + 1] = arr[j]; j--;
        }
        arr[j + 1] = key;
    }
}

// 4. Shell Sort (★Basic: N/2 Gap 사용)
void shell_sort(Student arr[], int n, CompareFunc cmp) {
    // Ciura sequence 대신 단순 반절 나누기 사용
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

// 5. Quick Sort (★Basic: Left Pivot 사용)
void quick_sort_recursive(Student arr[], int left, int right, CompareFunc cmp) {
    if (left >= right) return;

    // 최적화 없음: 가장 왼쪽을 피벗으로 설정
    Student pivot = arr[left];
    int i = left + 1;
    int j = right;

    while (i <= j) {
        while (i <= right && cmp(&arr[i], &pivot) <= 0) i++;
        while (j > left && cmp(&arr[j], &pivot) >= 0) j--;
        if (i < j) swap(&arr[i], &arr[j]);
    }
    swap(&arr[left], &arr[j]); // 피벗 위치 확정

    quick_sort_recursive(arr, left, j - 1, cmp);
    quick_sort_recursive(arr, j + 1, right, cmp);
}
void quick_sort(Student arr[], int n, CompareFunc cmp) {
    quick_sort_recursive(arr, 0, n - 1, cmp);
}

// 6. Heap Sort (표준)
void heapify(Student arr[], int n, int i, CompareFunc cmp) {
    int largest = i;
    int l = 2 * i + 1; int r = 2 * i + 2;
    if (l < n && cmp(&arr[l], &arr[largest]) > 0) largest = l;
    if (r < n && cmp(&arr[r], &arr[largest]) > 0) largest = r;
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest, cmp);
    }
}
void heap_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i, cmp);
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]); heapify(arr, i, 0, cmp);
    }
}

// 7. Merge Sort (표준)
void merge(Student arr[], int l, int m, int r, CompareFunc cmp) {
    int n1 = m - l + 1; int n2 = r - m;
    Student* L = (Student*)malloc(n1 * sizeof(Student));
    Student* R = (Student*)malloc(n2 * sizeof(Student));
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (cmp(&L[i], &R[j]) <= 0) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L); free(R);
}
void merge_sort_rec(Student arr[], int l, int r, CompareFunc cmp) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort_rec(arr, l, m, cmp);
        merge_sort_rec(arr, m + 1, r, cmp);
        merge(arr, l, m, r, cmp);
    }
}
void merge_sort(Student arr[], int n, CompareFunc cmp) {
    merge_sort_rec(arr, 0, n - 1, cmp);
}

// 8. Radix Sort (ID Only)
void radix_sort(Student arr[], int n, CompareFunc cmp) {
    if (cmp != cmp_id_asc) return;
    Student* output = (Student*)malloc(n * sizeof(Student));
    int max_id = 0;
    for (int i = 0; i < n; i++) if (arr[i].id > max_id) max_id = arr[i].id;
    for (int exp = 1; max_id / exp > 0; exp *= 10) {
        int count[10] = { 0 };
        for (int i = 0; i < n; i++) count[(arr[i].id / exp) % 10]++;
        for (int i = 1; i < 10; i++) count[i] += count[i - 1];
        for (int i = n - 1; i >= 0; i--) {
            output[count[(arr[i].id / exp) % 10] - 1] = arr[i];
            count[(arr[i].id / exp) % 10]--;
        }
        for (int i = 0; i < n; i++) arr[i] = output[i];
    }
    free(output);
}

// 9. Tree Sort (★Basic: Simple BST - Unbalanced)
typedef struct Node {
    Student data;
    struct Node* left, * right;
} Node;

Node* newNode(Student item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->left = temp->right = NULL;
    return temp;
}
Node* insert(Node* node, Student key, CompareFunc cmp) {
    if (node == NULL) return newNode(key);
    // 단순 BST: 균형 맞추는 로직(AVL) 없음
    if (cmp(&key, &node->data) < 0) node->left = insert(node->left, key, cmp);
    else if (cmp(&key, &node->data) > 0) node->right = insert(node->right, key, cmp);
    return node;
}
void storeSorted(Node* root, Student arr[], int* i) {
    if (root != NULL) {
        storeSorted(root->left, arr, i);
        arr[(*i)++] = root->data;
        storeSorted(root->right, arr, i);
    }
}
void freeTree(Node* root) {
    if (root != NULL) {
        freeTree(root->left); freeTree(root->right); free(root);
    }
}
void tree_sort(Student arr[], int n, CompareFunc cmp) {
    Node* root = NULL;
    for (int i = 0; i < n; i++) root = insert(root, arr[i], cmp);
    int i = 0;
    storeSorted(root, arr, &i);
    freeTree(root);
}

// ---------------------------------------------------------
// [4] 테스트 실행기
// ---------------------------------------------------------
typedef void (*SortFunc)(Student[], int, CompareFunc);

void run_test(const char* alg_name, SortFunc sort_func,
    Student* original_data, int n,
    const char* criteria_name, CompareFunc cmp,
    int is_stable_req, int has_duplicates) {

    int is_algo_stable = (strcmp(alg_name, "Bubble") == 0 ||
        strcmp(alg_name, "Insert") == 0 ||
        strcmp(alg_name, "Merge") == 0);
    if (is_stable_req && !is_algo_stable) return;

    if (strcmp(alg_name, "Radix") == 0) {
        if (strcmp(criteria_name, "ID ASC") != 0) return;
    }
    if (has_duplicates) {
        if (strcmp(alg_name, "Heap") == 0 || strcmp(alg_name, "Tree") == 0) return;
    }

    unsigned long long total_comp = 0;
    clock_t start = clock();

    for (int t = 0; t < NUM_TRIALS; t++) {
        Student* temp = (Student*)malloc(sizeof(Student) * n);
        memcpy(temp, original_data, sizeof(Student) * n);
        g_comp_count = 0;
        sort_func(temp, n, cmp);
        total_comp += g_comp_count;
        free(temp);
    }

    clock_t end = clock();
    double time_sec = (double)(end - start) / CLOCKS_PER_SEC;

    char mem_usage[10];
    if (strcmp(alg_name, "Merge") == 0 || strcmp(alg_name, "Tree") == 0 || strcmp(alg_name, "Radix") == 0)
        strcpy_s(mem_usage, sizeof(mem_usage), "High");
    else if (strcmp(alg_name, "Quick") == 0 || strcmp(alg_name, "Shell") == 0)
        strcpy_s(mem_usage, sizeof(mem_usage), "Med");
    else
        strcpy_s(mem_usage, sizeof(mem_usage), "Low");

    printf("[%s]\t %-12s | Comp: %10llu | Time: %.2fs | Mem: %s\n",
        alg_name, criteria_name, total_comp / NUM_TRIALS, time_sec, mem_usage);
}

// ---------------------------------------------------------
// [5] 메인 함수
// ---------------------------------------------------------
int main() {
    int n = 0;
    Student* data = load_students("dataset_id_ascending.csv", &n);

    if (!data) return 1;

    printf(">>> Dataset Loaded: %d records (dataset_id_ascending.csv)\n", n);
    printf(">>> [Assignment A] Basic Implementation Check\n");
    printf("========================================================================\n");

    SortFunc algos[] = {
        bubble_sort, selection_sort, insertion_sort,
        shell_sort, quick_sort, heap_sort,
        merge_sort, radix_sort, tree_sort
    };
    const char* names[] = {
        "Bubble", "Select", "Insert",
        "Shell", "Quick", "Heap",
        "Merge", "Radix", "Tree"
    };
    int num_algos = 9;

    // [실험 1] ID
    printf("\n--- [1] ID Criteria (Unique Data) ---\n");
    for (int i = 0; i < num_algos; i++) run_test(names[i], algos[i], data, n, "ID ASC", cmp_id_asc, 0, 0);

    // [실험 2] NAME
    printf("\n--- [2] NAME Criteria (May have duplicates) ---\n");
    for (int i = 0; i < num_algos; i++) run_test(names[i], algos[i], data, n, "NAME DESC", cmp_name_desc, 0, 1);

    // [실험 3] GENDER
    printf("\n--- [3] GENDER Criteria (Stable Sort Only) ---\n");
    for (int i = 0; i < num_algos; i++) run_test(names[i], algos[i], data, n, "GENDER ASC", cmp_gender_asc, 1, 1);

    // [실험 4] GRADE
    printf("\n--- [4] GRADE Criteria (Total->Kor->Eng->Math) ---\n");
    for (int i = 0; i < num_algos; i++) run_test(names[i], algos[i], data, n, "SCORE DESC", cmp_score_desc, 0, 1);

    free(data);
    return 0;
}