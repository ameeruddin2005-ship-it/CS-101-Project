long long simpleHash (string text) {
    long long hash = 7;
    for (int i = 0; i <(int) text.length(); i++) {
        hash = hash * 31 + text[i];
        if (hash < 0) {
            hash = -hash;
        }
    }
    return (hash % 9000000000) + + 100000000
}

