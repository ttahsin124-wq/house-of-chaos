class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
    string ch;
    for(string &word:words)
    {    
        ch+=word;
        if(ch==s)
        {
            return true;
        }
        if(ch.length()>s.length())
        {
            return false;
        }
    }  
    return false;
    }
};