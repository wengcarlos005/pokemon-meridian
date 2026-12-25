"""Kanto towns redrawn with the Johto building set. The people, scripts and doors are the ones of the original map, in its
order (saves and scripts know them by number); only where they stand changes. `reach` starts where the player walks in."""
KANTO = {
 'ViridianCity_Frlg': dict(sec='VIRIDIAN', layout='LAYOUT_VIRIDIAN_CITY', size=(48, 40), foreign='NW', start=(23, 39), exits=[(20, 0), (0, 18)],
  open=[(2, 2, 46, 38)],
  trees=[(2, 2, 12, 8), (12, 6, 18, 8), (16, 2, 18, 4), (2, 8, 20, 10), (24, 8, 46, 10), (2, 10, 20, 12), (22, 10, 46, 12),
         (2, 20, 14, 22), (2, 24, 14, 26), (2, 34, 8, 38), (42, 32, 46, 38), (26, 2, 30, 4)],
  rect=[('B', 23, 8, 24, 9), ('B', 17, 5, 18, 6), ('B', 13, 23, 14, 24), ('w', 34, 2, 42, 7), ('f', 25, 5, 32, 7), ('f', 24, 13, 32, 15),
        ('f', 27, 20, 41, 21), ('w', 29, 30, 39, 36), ('f', 16, 27, 21, 29), ('f', 12, 35, 20, 37), ('f', 3, 13, 7, 15), ('.', 20, 0, 24, 5), ('s', 20, 1, 24, 5)],
  path=[('o', [(20, 5), (20, 18)]), ('s', [(0, 18), (5, 18)]), ('o', [(6, 18), (42, 18)]), ('o', [(22, 18), (22, 38)]), ('o', [(24, 18), (24, 38)]), ('o', [(24, 26), (42, 26)]), ('o', [(10, 32), (22, 32)])],
  build=[('center', 32, 26, 0), ('viridian', 10, 18, 1), ('gym', 11, 32, 2), ('school', 36, 18, 3), ('mart', 40, 26, 4)],
  object_events=[(3, 22), (13, 22), (9, 32), (21, 6), (22, 13), (33, 28), (17, 22), (17, 4), (13, 3)],
  coord_events=[(21, 11), (11, 32), (20, 8), (22, 8)], bg_events=[(24, 3), (15, 31), (21, 30), (24, 16), (11, 31)], doors_with_text=[4],
  heal=dict(id='HEAL_LOCATION_VIRIDIAN_CITY', x=32, y=26), clones=[('Route2_Frlg', 'LOCALID_VIRIDIAN_BORDER_TREE', 5, 84)]),
}
