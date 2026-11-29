# LeetCode

Personal algorithm practice in C++20 and Python 3 using [Leetgo](https://github.com/j178/leetgo).

## Start

Clone the repository, open it in VS Code, and select **Dev Containers: Reopen in Container** (requires Docker and the Dev Containers extension).

The container installs GCC/G++, GDB, Python 3, and Leetgo v1.5.2. No host compiler or Python installation is needed.

## Authentication

Copy `.env.example` to `.env`. Log in to leetcode.com in your browser and use its developer tools to find the cookies for that site. Set `LEETCODE_SESSION` from the corresponding cookie, `LEETCODE_CSRFTOKEN` from `csrftoken`, and `LEETCODE_CFCLEARANCE` from `cf_clearance` if present. Keep these private; `.env` is ignored by Git. Refresh expired cookies as needed. See the [upstream authentication documentation](https://github.com/j178/leetgo#leetcode-credentials).

## Practice

Run the following in the VS Code terminal inside the container.

```sh
# C++20 (default)
leetgo pick 78
leetgo test 78 -L
leetgo submit 78

# Python
leetgo pick 78 -l python3
leetgo test 78 -L -l python3
leetgo submit 78 -l python3
```

Edit the generated solution before testing or submitting. Solutions live under `cpp/` and `python/`. Add inputs and expected outputs to the generated `testcases.txt` for additional local tests. Without `-L`, testing uses LeetCode's remote service. Initial problem retrieval and any dependency bootstrapping require network access.

The repository is public: commit your own solutions, not credentials or copied problem statements. Generated `question.md` files are ignored.

## Smoke check

```sh
leetgo --version
g++ --version
python3 --version
leetgo pick 1
leetgo pick 1 -l python3
```

Solve the generated problem in both languages and run the local tests with `-L`.
