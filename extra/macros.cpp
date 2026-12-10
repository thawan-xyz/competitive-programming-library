template <class T> istream &operator>>(istream &s, vector<T> &a) { for (auto &i : a) s >> i; return s; }
template <class T> ostream &operator<<(ostream &s, const vector<T> &a) { for (auto p = ""; auto &i : a) s << p << i, p = " "; return s; }

void scan(auto&... args) {(cin >> ... >> args);}
void print(auto&&... args) {(cout << ... << args);}
