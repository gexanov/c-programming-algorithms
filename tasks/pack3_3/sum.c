typedef long long int64_t;

int g_n;
static int64_t g_pref[100000 + 1];

void Init(const int *arr, int n) {
    int i;
    g_n = n;
    g_pref[0] = 0;
    for (i = 0; i < n; ++i) {
        g_pref[i + 1] = g_pref[i] + (int64_t)arr[i];
    }
}

int64_t Sum(int l, int r) {
    return g_pref[r] - g_pref[l];
}
