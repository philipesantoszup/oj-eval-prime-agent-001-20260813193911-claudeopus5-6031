#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

// Arbitrary-precision signed integer addition (robust to very large inputs).
struct Num {
    int sign;            // +1 or -1
    std::string mag;     // decimal digits, most significant first, no leading zeros
};

static bool readToken(std::string &out) {
    out.clear();
    int c = getchar();
    while (c != EOF && isspace(c)) c = getchar();
    if (c == EOF) return false;
    while (c != EOF && !isspace(c)) { out.push_back((char)c); c = getchar(); }
    return true;
}

static Num parseNum(const std::string &s) {
    Num n; n.sign = 1;
    size_t i = 0;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) { if (s[i] == '-') n.sign = -1; ++i; }
    while (i < s.size() && s[i] == '0') ++i;
    n.mag = s.substr(i);
    if (n.mag.empty()) { n.mag = "0"; n.sign = 1; }
    return n;
}

static int cmpMag(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}

static std::string addMag(const std::string &a, const std::string &b) {
    std::string r;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int s = carry;
        if (i >= 0) s += a[i--] - '0';
        if (j >= 0) s += b[j--] - '0';
        r.push_back((char)('0' + s % 10));
        carry = s / 10;
    }
    std::reverse(r.begin(), r.end());
    return r;
}

// requires |a| >= |b|
static std::string subMag(const std::string &a, const std::string &b) {
    std::string r;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, borrow = 0;
    while (i >= 0) {
        int s = (a[i] - '0') - borrow - (j >= 0 ? (b[j] - '0') : 0);
        if (s < 0) { s += 10; borrow = 1; } else borrow = 0;
        r.push_back((char)('0' + s));
        --i; if (j >= 0) --j;
    }
    while (r.size() > 1 && r.back() == '0') r.pop_back();
    std::reverse(r.begin(), r.end());
    return r;
}

int main() {
    std::string sa, sb;
    if (!readToken(sa)) return 0;
    if (!readToken(sb)) sb = "0";
    Num a = parseNum(sa), b = parseNum(sb);

    int sign;
    std::string mag;
    if (a.sign == b.sign) {
        sign = a.sign;
        mag = addMag(a.mag, b.mag);
    } else {
        int c = cmpMag(a.mag, b.mag);
        if (c == 0) { sign = 1; mag = "0"; }
        else if (c > 0) { sign = a.sign; mag = subMag(a.mag, b.mag); }
        else { sign = b.sign; mag = subMag(b.mag, a.mag); }
    }
    if (mag == "0") sign = 1;
    if (sign < 0) putchar('-');
    fputs(mag.c_str(), stdout);
    putchar('\n');
    return 0;
}
