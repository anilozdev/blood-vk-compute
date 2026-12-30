# Phase 2: Blood-side layout measurement (resolved)

## Requirement
Offsets/sizes must come from compiled Blood program (or compiler-emitted layout data), not Python parser.

## Repro (works)
Outside project `/tmp/layout_repro` (Blood 0.0.26).

C:
```c
typedef struct { int32_t a; uint64_t b; uint32_t c; } S;
int check_one(const S *s){ return (s->a==1 && s->b==0x1122334455667788ULL && s->c==3) ? 1 : 0; }
int check_two(const S *s){ return (s[0].a==1 && s[1].a==11 && s[1].c==33) ? 1 : 0; }
```

Blood:
```blood
@repr(C) pub struct S { pub a: i32 pub b: u64 pub c: u32 }
extern service Check {
  fn check_one(s: S) -> i32 = "check_one"
  fn check_two(@ptr s: [S]) -> i32 = "check_two"
}
```

Command:
```sh
blood run layout_repro.main
```
Output:
```text
ok: sentinel layout + stride
```

## Conclusion
Workaround viable: pass borrowed flat @repr(C) struct as `const T*`; use `@ptr [T]` for 2-element stride check. No `@ptr` on struct.
