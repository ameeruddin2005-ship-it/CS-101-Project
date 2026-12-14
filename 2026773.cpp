void saveClaims(Claim claims[], int claimCount) {
    ofstream out("claims.txt");
    for (int i = 0; i < claimCount; i++) {
        out << claims[i].claimId << SEP
            << claims[i].itemId << SEP
            << claims[i].claimantRegNo << SEP
            << claims[i].proof << SEP
            << claims[i].status << SEP
            << claims[i].staffRegNo << SEP
            << claims[i].date << "\n";
    }
    out.close();
}

void loadClaims(Claim claims[], int& claimCount) {
    claimCount = 0;
    ifstream in("claims.txt");
    string line;
    while (getline(in, line) && claimCount < MAX_CLAIMS) {
        if (line.empty()) continue;
        string p[7];
        size_t pos = 0;
        int idx = 0;
        while (idx < 6) {
            size_t next = line.find(SEP, pos);
            if (next == string::npos) break;
            p[idx++] = line.substr(pos, next - pos);
            pos = next + 1;
        }
        p[6] = line.substr(pos);
        if (idx < 6) continue;

        claims[claimCount].claimId = p[0];
        claims[claimCount].itemId = p[1];
        claims[claimCount].claimantRegNo = p[2];
        claims[claimCount].proof = p[3];
        claims[claimCount].status = p[4];
        claims[claimCount].staffRegNo = p[5];
        claims[claimCount].date = p[6];
        claimCount++;
    }
    in.close();
}
void createDefaultAdmin(User users[],int& userCount);
string inputClaimProof();
void submitClaim(Claim claims[],int& claimCount,Item items[],string
