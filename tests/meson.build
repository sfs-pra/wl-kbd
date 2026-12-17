glib_dep = dependency('glib-2.0')

test_shortcut_hint = executable('test-shortcut-hint',
  [
    'test_shortcut_hint.c',
    '../src/shortcut_hint.c',
  ],
  dependencies: [glib_dep],
  include_directories: include_directories('../src'),
)

test('shortcut-hint', test_shortcut_hint)

test_layout_code = executable('test-layout-code',
  [
    'test_layout_code.c',
    '../src/layout_code.c',
  ],
  dependencies: [glib_dep, xkb_dep, xkbreg_dep],
  include_directories: include_directories('../src'),
)

test('layout-code', test_layout_code)
