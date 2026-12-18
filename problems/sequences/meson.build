problems = [
  '001-max-min',
  '002-reverse',
  '003-second-largest',
  '004-is-sorted',
  '006-duplicates',
  '007-move-zeros',
  '008-partition-even-odd',
  '009-rotate-left',
  '010-missing-number',
  '011-longest-run',
  '012-intersection',
  '015-partition',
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
