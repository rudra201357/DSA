class Solution {
public:
    char repeatedCharacter(string s) {
        int arr[26] = {0};
        for(int i=0;i<s.length();i++){
            if(arr[s[i]-97]==1) return s[i];
             arr[s[i]-97]++;
        }
        return 'a';
    }
};