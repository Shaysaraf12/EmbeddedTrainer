int live_images = 0; // how many Image objects exist right now

struct Shape {
    virtual ~Shape() {}
    virtual double area() const = 0;
};

struct Image : Shape {
    int* pixels;
    Image() : pixels(new int[1000]) { live_images++; }
    ~Image() { delete[] pixels; live_images--; }
    double area() const override { return 1000; }
};

Shape* make_image() { return new Image(); }

void destroy(Shape* shape) { delete shape; }
