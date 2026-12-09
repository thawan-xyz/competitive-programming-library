void scan(auto&... args) {(cin >> ... >> args);}

void print(auto&&... args) {(cout << ... << args);}

template <class T> istream &operator>>(istream &is, vector<T> &a) {
    for (auto &i : a) is >> i;
    return is;
}

template <class T> ostream &operator<<(ostream &os, const vector<T> &a) {
    for (int i = 0; i < a.size(); ++i) {
        if (i > 0) os << ' ';
        os << a[i];
    }
    return os;
}
