fn factorial(n: int) -> int {
    if n <= 1 {
        return 1
    }
    return n * factorial(n - 1)
}

fn main(args: void) -> void {
    value: int = 5
    if value > 0 and true {
        print(factorial(value))
    } else {
        print("invalid")
    }
}
