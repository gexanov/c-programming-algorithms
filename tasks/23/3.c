#include <stdio.h>
#include <stdlib.h>





int main()
{
    int n;
    scanf("%d", &n);
    int nums[n];
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &nums[i]);
        sum += nums[i];
    }
    if (sum % 2 != 0)
    {
        printf("false");
    }
    else
    {
        int target = sum /2;
        int dp[target+1];
        dp[0] = 1;
        for (int i = 1; i <= target; i++)
        {
            dp[i] = 0;
        }
        int x;
        for (int i = 0; i < n; i++)
        {
            x = nums[i];
            for (int s = target; s >= x; s--)
            {
                dp[s] = dp[s] || dp[s-x];
                
            }
        }
        if (dp[target]== 1)
        {
            printf("true");
        } 
        else
        {
            printf("false");
        }
    }
    return 0;
}