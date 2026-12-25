**מה ידפיס?**

```cpp
struct Base {
    Base() { hello(); }
    virtual void hello() { std::cout << "Base "; }
};

struct Derived : Base {
    void hello() override { std::cout << "Derived "; }
};

int main() {
    Derived d;
    d.hello();
}
```

```quiz
מה יודפס?
- `Derived Derived` | לא. בזמן ש-`Base()` רץ, החלק של `Derived` עוד לא נבנה.
+ `Base Derived` | נכון. בתוך ה-constructor של `Base`, האובייקט הוא עדיין `Base`, ולכן הקריאה הווירטואלית מגיעה ל-`Base::hello`. אחרי שהבנייה מסתיימת, `d.hello()` מגיע ל-`Derived`.
- `Base Base` | לא. אחרי שהאובייקט נבנה עד הסוף, הקריאה הווירטואלית מגיעה ל-`Derived`.
```

**למה זה ככה:** אם הקריאה הייתה מגיעה ל-`Derived::hello`, היא הייתה יכולה להשתמש בשדות של `Derived` שעוד לא אותחלו. אותו דבר קורה ב-destructor: בזמן ש-`~Base` רץ, החלק של `Derived` כבר נהרס.
