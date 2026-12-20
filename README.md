# 第三届退役杯

第三届退役杯（endfile / sort / saya）题面、题解、标准程序、对拍暴力与数据生成器。

## 题目与文件

| 题目 | 标准程序 | 对拍暴力 | 数据生成器 |
| --- | --- | --- | --- |
| saya | `saya.cpp` | `saya_f.cpp` | `saya_m.cpp` |
| endfile | `endfile.cpp` | — | `endfile_m.cpp` |
| sort | `sort.cpp` | — | — |

- `*_m.cpp` 为数据生成器，默认输出到标准输出。
- `saya_f.cpp` 为小数据对拍用暴力程序。
- 题面中的 hhh 题未包含在本仓库中。

## 题面与题解

- 题面：[Markdown](<第三届 退役杯.md>) / [PDF](<第三届 退役杯.pdf>)
- 题解：[Markdown](<退役杯3 题解.md>) / [PDF](<退役杯3 题解.pdf>)

## 编译与生成数据

```bash
g++ -std=c++17 -O2 -o saya saya.cpp
g++ -std=c++17 -O2 -o saya_m saya_m.cpp
./saya_m > 1.in
./saya < 1.in > 1.out
```

## 数据说明

本仓库不包含测试数据、选手提交源码及评测结果，仅保留数据生成器源码。

## License

GPL-3.0-only，详见 [LICENSE](LICENSE)。
