problems = [
  '001-max-min',
  '002-reverse',
  '003-second-largest',
  '004-is-sorted',
  '006-duplicates',
]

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

  test(p, exe, suite: 'sequences')
endforeach
