# PizDOS

[![CI](https://github.com/CIS-osdev/PizDOS/actions/workflows/ci.yml/badge.svg)](https://github.com/CIS-osdev/PizDOS/actions/workflows/ci.yml)

- Платформа: QEMU virt (AMD64 + ARM64)
- Язык: C (стандарт C11)
- Загрузчик: Limine (последняя версия)
- Сборка: Make+Github CI+статические анализаторы
- Тип ядра: Монолит
- Референс: xv6 (тип юникса, но можно вообще забить и взять другое)
- Лицензия: GPLv3
- Фичи: SMP, TCP/IP (LwIP??), Flanterm, unqlite, libcpuid
- Планировщик: Round-robin с поддержкой smp
- Цель: Self-hosting