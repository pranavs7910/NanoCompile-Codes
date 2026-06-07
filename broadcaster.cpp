    #include <vector>
    #include <optional>

std::optional<std::vector<int64_t>>
broadcastShape(const std::vector<int64_t>& a,
               const std::vector<int64_t>& b) {
    int rankA = a.size();
    int rankB = b.size();
    int rankOut = (rankA > rankB) ? rankA : rankB;

    std::vector<int64_t> result(rankOut);

    for (int i = -1; i >= -rankOut; i--) {
        // right aligned : negative indexed
        // pad with 1
        int64_t dimA = (-i <= rankA) ? a[rankA + i] : 1;
        int64_t dimB = (-i <= rankB) ? b[rankB + i] : 1;

        // reject zero or negative
        if (dimA <= 0 || dimB <= 0)
            return std::nullopt;

        if (dimA == dimB)
            result[rankOut + i] = dimA;
        else if (dimA == 1)
            result[rankOut + i] = dimB;
        else if (dimB == 1)
            result[rankOut + i] = dimA;
        else
            return std::nullopt;
    }

    return result;
}
