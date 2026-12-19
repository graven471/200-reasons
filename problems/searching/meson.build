problems = ['021-search-sorted']

foreach p : problems
  exe = executable(
    p,
    [
      p / 'solution.c',
      p / 'test.c',
    ],
    include_directories: common_inc,
    dependencies: unity_dep,
  )

  test(p, exe, suite: 'searching')
endforeach
