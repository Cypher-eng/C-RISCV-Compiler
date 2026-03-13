int f() {
    int sum = 0;
    int x = 10;
    int i = 0;

    for (i = 1; i <= 5; i = i + 1) {
        if (i - 3) {
            sum = sum + i * 2;
        } else {
            sum = sum - 5;
        }
    }

    while (x > 8) {
        sum = sum + 1;
        x = x - 1;
    }

    return sum;
}
