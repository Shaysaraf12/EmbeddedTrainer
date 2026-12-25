**מה ידפיס?**

```cpp
int counter() {
    static int n = 0;
    return ++n;
}

int main() {
    counter();
    counter();
    std::cout << counter();
}
```

```quiz
מה יודפס?
- `1` | לא. משתנה `static` בתוך פונקציה לא מתאפס בכל קריאה.
+ `3` | נכון. `static int n = 0` מאותחל רק בקריאה הראשונה, והערך שלו נשמר בין הקריאות: 1, 2 ואז 3.
- `0` | לא. `++n` מגדיל את `n` לפני שהוא מוחזר.
```

**ועוד אחת:**

```cpp
void add(int x)      { x += 10; }
void add_ref(int& x) { x += 10; }

int main() {
    int a = 1;
    add(a);
    add_ref(a);
    std::cout << a;
}
```

```quiz
מה יודפס?
- `21` | לא. `add` מקבלת עותק, ולכן השינוי שלה לא מגיע ל-`a`.
+ `11` | נכון. `add` משנה עותק שנמחק בסוף הפונקציה. רק `add_ref`, שמקבלת reference, משנה את `a` עצמו.
- `1` | לא. `add_ref` מקבלת reference, ולכן היא כן משנה את `a`.
```
