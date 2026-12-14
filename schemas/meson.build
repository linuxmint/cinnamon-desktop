desktop_gschemas = [
  'a11y.applications',
  'a11y.keyboard',
  'a11y.magnifier',
  'a11y.mouse',
  'background',
  'default-applications',
  'input-sources',
  'interface',
  'keybindings.media-keys',
  'keybindings.wm',
  'keybindings',
  'lockdown',
  'media-handling',
  'notifications',
  'peripherals',
  'privacy',
  'screensaver',
  'session',
  'sound',
  'thumbnail-cache',
  'thumbnailers',
  'wm.preferences',
]

gschema_conf = configuration_data()
gschema_conf.set('datadir', join_paths(get_option('prefix'), get_option('datadir')))

foreach schema : desktop_gschemas
  schema_file = 'org.cinnamon.desktop.' + schema + '.gschema.xml'

  schema_configured = configure_file(
    input : schema_file + '.in',
    output: schema_file,
    configuration : gschema_conf,
    install : true,
    install_dir : get_option('datadir') / 'glib-2.0' / 'schemas'
  )

  if schema == 'interface'
    interface_schema = schema_configured
  endif
endforeach

wall_clock_test_schemas = custom_target('wall-clock-test-schemas',
  input: [gsettings_enums, interface_schema],
  output: 'gschemas.compiled',
  command: [find_program('glib-compile-schemas'), '--strict',
    '--targetdir', '@OUTDIR@',
    '--schema-file', '@INPUT0@',
    '--schema-file', '@INPUT1@',
  ],
)

test('wall-clock-format', test_wall_clock_format,
  depends: wall_clock_test_schemas,
  env: [
    'GSETTINGS_SCHEMA_DIR=' + meson.current_build_dir(),
    'GSETTINGS_BACKEND=memory',
    'LC_ALL=C',
  ],
)
