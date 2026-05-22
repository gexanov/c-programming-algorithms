typedef long long int64_t;

int scanf(const char *format, ...);
int printf(const char *format, ...);

void Init(const int *arr, int n);
int Query(int l, int64_t sum);

static int arr[100000];

int main(void) {
    int n;
    int m;
    int i;

    if (scanf("%d%d", &n, &m) != 2) {
        return 0;
    }

    for (i = 0; i < n; ++i) {
        scanf("%d", &arr[i]);
    }

    Init(arr, n);

    for (i = 0; i < m; ++i) {
        int l;
        int r;
        int64_t s;
        scanf("%d%lld", &l, &s);
        r = Query(l, s);
        printf("%d\n", r);
    }

    return 0;
}
