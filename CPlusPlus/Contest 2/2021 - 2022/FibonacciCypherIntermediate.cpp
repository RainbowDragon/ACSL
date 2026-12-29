/**
 * ACSL 2021-2022 - Contest 2 - Fibonacci Cypher - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <string>

/*
 * Complete the 'fib_cypher' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER num1
 *  2. INTEGER num2
 *  3. CHARACTER key
 *  4. STRING msg
 */
std::string fib_cypher(int num1, int num2, char key, const std::string& msg) {
    std::array<int, 20> fib{};
    fib[0] = num1 % 26;
    fib[1] = num2 % 26;
    for (std::size_t i = 2; i < 20; ++i) {
        fib[i] = (fib[i - 1] + fib[i - 2]) % 26;
    }

    int key_offset = key - 'a';
    std::string result;

    for (std::size_t i = 0; i < msg.size(); ++i) {
        int offset = (fib[i % 20] + key_offset) % 26 + 'a';
        int encoded = offset * 3 + static_cast<unsigned char>(msg[i]);
        if (i > 0) {
            result.push_back(' ');
        }
        result += std::to_string(encoded);
    }

    return result;
}

int main() {
    struct TestCase {
        int num1;
        int num2;
        char key;
        std::string msg;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {3, 7, 'h', "ACSL c2", "386 400 425 439 347 465 341"},
        {
            4,
            9,
            's',
            "Python Programming is easier than programming in Java.",
            "437 415 422 437 405 470 341 404 480 456 469 480 406 439 403 462 416 421 389 435 472 326 407 430 409 465 410 438 398 461 470 463 419 362 406 471 417 421 471 427 466 403 411 443 397 392 414 434 398 419 463 484 406 376",
        },
        {
            2,
            5,
            'a',
            "Fibonacci Numbers are found in many places including the Mandelbrot Set.",
            "367 411 410 438 458 403 462 399 399 335 384 435 442 458 425 429 463 326 448 468 398 338 414 438 465 416 463 332 399 413 338 427 430 470 445 347 460 402 448 453 398 421 344 432 458 405 471 417 394 408 416 421 365 476 428 416 380 371 448 464 397 407 420 425 462 417 479 332 377 404 422 364",
        },
        {
            0,
            1,
            'j',
            "Help ME figure out how to solve this problem!",
            "390 422 429 436 359 410 411 389 405 447 430 468 474 416 389 465 432 467 380 407 429 440 353 440 438 365 457 468 411 460 428 383 476 419 462 469 347 463 462 414 416 429 422 433 360",
        },
        {
            4,
            8,
            'z',
            "It is 9:30 in the morning EST, but 6:30 on the West Coast.",
            "373 428 356 453 421 398 363 364 375 390 332 459 476 386 470 446 431 338 457 477 414 422 429 458 409 398 375 389 408 386 332 452 483 470 386 396 388 357 396 398 411 422 356 464 410 467 338 393 425 457 416 386 433 465 451 457 446 352",
        },
        {
            1,
            2,
            'a',
            "Fibonacci cyphers are fun to encode and decode.",
            "364 402 398 417 425 427 453 414 405 356 432 487 442 431 467 438 436 386 403 405 395 329 402 423 425 362 470 426 332 425 443 465 441 427 467 356 418 464 406 323 394 398 399 417 415 431 400",
        },
        {
            4,
            7,
            'x',
            "You may only use C++, Java, and Python in HackerRank.",
            "383 414 432 368 400 442 475 371 444 422 471 436 350 468 424 401 359 412 355 340 338 335 389 433 409 442 398 371 430 422 463 347 398 472 425 404 438 455 344 402 404 335 387 433 390 452 455 453 415 409 473 422 364",
        },
        {
            7,
            10,
            'p',
            "Madam, I'm Adam is one of the most common palindromes.",
            "434 463 409 436 421 359 323 421 342 424 392 404 463 463 424 377 429 448 353 429 467 467 341 450 414 347 407 452 404 347 469 450 478 482 347 444 435 442 430 429 467 398 421 436 420 420 401 448 417 426 469 440 478 412",
        },
        {
            16,
            9,
            'l',
            "What happens when the first number is greater than the second?",
            "381 455 418 464 377 395 409 469 457 401 431 412 326 464 419 437 437 371 458 461 395 383 423 453 459 406 428 389 455 417 430 395 395 459 347 441 442 371 445 471 395 448 437 449 459 323 428 461 442 410 353 413 398 446 347 451 428 438 453 467 394 414",
        },
        {
            11,
            13,
            'q',
            "The ratio of 2 adjacent Fibonacci numbers in the sequence approaches the Golden number, phi, which is approx. 1.618...",
            "378 404 434 326 480 418 464 435 450 362 441 423 344 344 377 397 406 451 409 417 395 410 449 326 436 426 446 441 449 427 429 420 417 326 455 417 415 443 413 432 409 332 438 404 398 437 452 431 371 445 431 434 429 395 455 399 407 377 409 430 406 414 444 391 465 425 449 445 371 446 434 422 344 365 456 408 406 446 422 350 404 417 442 392 467 435 392 362 451 434 435 365 344 413 449 405 405 449 344 423 409 332 430 406 478 435 459 450 385 362 379 367 366 343 401 346 352 391",
        },
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = fib_cypher(tc.num1, tc.num2, tc.key, tc.msg);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}