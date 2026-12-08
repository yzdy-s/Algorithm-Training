def main():
    import sys
    input = sys.stdin.read().split()
    ptr = 0
    n, m = int(input[ptr]), int(input[ptr+1])
    ptr += 2
    nights = []
    for _ in range(m):
        a = int(input[ptr])
        b = int(input[ptr+1])
        res = int(input[ptr+2])
        die = int(input[ptr+3])
        nights.append((a, b, res, die))
        ptr += 4

    # 预处理：第i夜开始占卜时的存活集合
    alive_list = []
    alive = set(range(1, n + 1))
    for a, b, r, d in nights:
        alive_list.append(set(alive))
        alive.discard(d)

    INF = 10**18
    # dp_prev[y]：上一轮结束后恶魔是y，最小错误数
    dp_prev = [INF] * (n + 1)
    for x in range(1, n + 1):
        dp_prev[x] = 0

    for i in range(m):
        a, b, rec, die = nights[i]
        S = alive_list[i]
        dp_curr = [INF] * (n + 1)
        # y：本轮占卜阶段的恶魔（上一轮留下来的恶魔）
        for y in range(1, n + 1):
            if dp_prev[y] == INF:
                continue
            # 计算本次占卜是否出错
            real = 1 if ((y == a) ^ (y == b)) else 0
            add = 0 if real == rec else 1
            ncost = dp_prev[y] + add

            if die != y:
                # 恶魔没死，继续是y
                if ncost < dp_curr[y]:
                    dp_curr[y] = ncost
            else:
                # 恶魔死了，必须从S里选 z != die
                for z in S:
                    if z == die:
                        continue
                    if ncost < dp_curr[z]:
                        dp_curr[z] = ncost
        dp_prev = dp_curr
    print(min(dp_prev))

if __name__ == "__main__":
    main()
