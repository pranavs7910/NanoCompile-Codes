 void test(string& name,
          const vector<int>& a,
          const vector<int>& b,
          bool PF) {

    auto result = broadcastShape(a, b);

    if (result.has_value() == PF)
        cout << "PASS: " << name << "\n";
    else
        cout << "FAIL: " << name << "\n";
}

    int main() {
    // equal ranks
    test("equal ranks same shape",{2,3,4},{2,3,4},true);
    test("equal ranks with 1s",{2,3,4},{2,1,4},true);

    // different ranks
    test("different ranks",{8,16,32},{16,1},true);
    test("different ranks with 1",{1,3,224,224},{1,3,1,1},true);

    // scalars
    test("scalar + tensor",{},{3,4},true);
    test("scalar + scalar",{},{},true);

    // invalid mismatched dimensions
    test("mismatch no 1s",{6,8},{6},false);
    test("mismatch high dim",{2,3,4},{5,3,4},false);

    // zero and negative
    test("zero dimension",{2,0,4},{2,3,4},false);
    test("negative dimension",{2,-1,4},{2,3,4},false);

    // high dimensional
    test("high dim valid",{1,32,112,112},{32,1,1},true);
    test("high dim invalid",{1,32,112,112},{32},false);
}
