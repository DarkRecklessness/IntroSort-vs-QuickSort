#show raw.where(block: true): it => {
  set text(font: "Consolas")
  block(
    fill: gray.lighten(90%), 
    stroke: 1.0pt + gray,
    inset: 10pt

  )[#it]
}

//#set text(font: "Consolas")


#let _heading_builder(
    is_bold: true,
    is_smallcapsed: false,
    is_underlined: false,
    font_size: 16pt,
    vspace: 1em,
    body
) = {
    if is_smallcapsed {
        body = smallcaps(body)
    }

    if is_underlined {
        body = underline(body)
    }

    let body = text(
        size: font_size,
        weight: if is_bold { "bold" } else { "regular" },
        body
    )

    v(vspace, weak: true)
    align(center, body)
    v(vspace, weak: true)
}

#let conf(
    title: none,
    subtitle: none,
    author: none,
    year: none,
    outline_opts: none,
    body
) = {
    set text(lang: "ru", size: 11pt)
    set par(justify: true)

    pagebreak(weak: true)

    set page(
        footer: align(center, {
            line(length: 100%, stroke: 0.5pt)
            context counter(page).display("1")
        }),
    )

    // Headings style
    show heading.where(level: 1): h => _heading_builder(
        is_bold: true,
        font_size: 16pt,
        h.body
    )

    show heading.where(level: 2): h => _heading_builder(
        is_bold: false,
        is_smallcapsed: true,
        font_size: 14pt,
        h.body
    )

    show heading.where(level: 3): h => _heading_builder(
        is_bold: false,
        is_smallcapsed: true,
        is_underlined: true,
        font_size: 12pt,
        h.body
    )

    body
}

#set text(size: 14pt)


= Анализ IntroSort
\
Анализ проводился на трех типах тестовых данных: случайных, обратно отсортированных и почти отсортированных.

Для анализа были написаны 2 класс: *ArrayGenerator*, который отвечает за генерацию 3 разных групп массивов, *SortTester* класс для удобного тестирования, который замеряет время работы сортировки и записывает данные в файл для дальнейшего анализа.
\
*Реализации классов в файле main.cpp*.

- *ArrayGenerator*: 
  - Массивы, заполненные случайными целыми числами в диапазоне [0, 10000]. Для генерации использовался генератор std::mt19937 и распределение std::uniform_int_distribution для обеспечения равномерного распределения.
  - Обратно отсортированные данные: Массивы, элементы которых упорядочены по невозрастанию.
  - Почти отсортированные данные: Массивы, полученные из полностью отсортированных путем выполнения небольшого числа случайных обменов (в данной реализации 1% от размера массива).

- *SortTester*:
  - Сортировка каждого массива запускалась 5 раз и бралось среднее время выполнения, для того что бы минимизировать влияние внешних факторов.
  - Метод измерения времени: Использовалась библиотека std::chrono и high_resolution_clock для максимальной точности (мс).

Результаты замеров были сохранены csv файлы, по этим данным были простоены графики зависимости среднего времени выполнения сортировки в зависимости от размера массива.  
\

=== Графики

#figure(
  image("random.png", width: 100%),
  supplement: [График],
  caption: [
    Производительность на случайных данных.
  ],
)

#figure(
  image("reverse.png", width: 100%),
  supplement: [График],
  caption: [
    Производительность на обратно отсортированных данных.
  ],
)

#figure(
  image("almost_sorted.png", width: 100%),
  supplement: [График],
  caption: [
    Производительность на почти отсортированных данных.
  ],
)

\
*Анализ графиков*

- Можно заметить "шум" на графиках. Вертикальные скачки на всех графиках это прямое следствие неудачного случайного выбора опорного элемента. Так же можно заметить горизонтальные участки с одинаковым временем работы, это в свою очередь следствие удачного выбора pivot'а несколько раз подряд (pivot делит массив почти пополам). *QuickSort* демонстрирует этот "шум" в большей степени, так как он полностью полагается на выбор опорного элемента, который иногда может быть неудачным, в то же время у *IntroSort* есть "страховочные" механизмы - переход на *HeapSort* при большой глубине рекурсии $ = 2 * log(N)$, и переход на *InsertionSort* при размере подмассива $<= 16$.

- Как и в сравнении MergeSort и MergeSort + InsertionSort, можно заметить, что при увеличении N разница времени работы в мс увеличивается, это объясняется разницей $T(n)$: $Delta T(n) = (c_1 - c_2) * N * log(N)$, то есть при увеличении N увеличивается и разница во времени работы 2-ух алгоритмов.

- Можно заметить большой относительный прирост производительности *IntroSort* на почти отсортированном массиве, так как при малых размерах массива вызывается *InsertionSort*, который сортирует такие подмассивы почти за линейное время.




= Вывод 
Оптимизация алгоритма *QuickSort* до гибридной версии *IntroSort*, которая переключается на *InsertionSort* при небольшом размере подмассива, и на *HeapSort* при большой глубине рекурсии, является сильным улучшением. Данная реализация не только уменьшает константу накладных расходов, за счет *InsertionSort*, что само по себе дает отличный прирост производительности, но и улучшает асимптотическую сложность в худшем случае - с $O(n^2)$ до $O(N*log(N))$ в худшем случае, за счет переключения на *HeapSort*.

\
\
\

*Ссылки на код*:
- Посылка на Codeforces:

  https://dsahse25.contest.codeforces.com/group/SLdI1pWUpC/contest/647790/submission/348222020

- Ссылка на репозиторий:

  https://github.com/DarkRecklessness/IntroSort-vs-QuickSort
