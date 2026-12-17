# Short shoulder lift

English · [繁體中文（台灣）](README.zh-TW.md)

Use [the 1:1 pattern](fallback.svg) for cardboard fit checks or a plywood build. Print with scaling off and check the 50 mm line. For a loaded build laminate the arm to 20 mm in plywood, bolt the face to a rigid base with steel angle brackets and through-bolt the servo ears. Cardboard is for layout only. A purchased rigid servo bracket can replace the face and foot.

## Fit before printing

Open [lift.scad](lift.scad) for the assembly preview. Dimensions are mm. The STLs use the defaults. A 25T designation specifies the spline count only. Fit a **metal 25T disc** matching the servo spline and center screw. The arm bolts to the disc. Measure every pattern first.

- [Arm](arm.stl) runs from x −16 to +50, height 32, thickness 20. Origin at the shaft. Ø9 center access, four Ø3.4 holes on an 18 mm pitch circle for M3 tapped disc, nominal OD 25 mm. Adjust hub and hornPCD as required. Make sure there is material between holes. Check bolt lengths against tapped depth and housing clearance.
- [Bracket](bracket.stl) has a 78 × 70 × 5 upright, a 40 mm rear foot extension and four Ø5.5 base holes. Case cutout 41 × 21 centered 39 across and 40 up. Ear holes Ø4.5 on 49.5 × 10 centers. Slide servo in from front with spline to left. Check depth and cable exit. Mount the pivot near shoulder height using a clamped riser as needed.
- Lay the 80 × 12.7 × 12.7 cell along the arm top at x 30–110, centered across thickness. Fasten only its fixed 20 mm end from below through two Ø5.5 holes at x 35 and 45. The [saddle](saddle.stl) sits on the opposite end, 20 × 32 × 6, Ø4.5 holes at x 95 and 105. Assume M5 fixed and M4 free, 5 mm end offsets and 10 mm pitch. Confirm actual threads, spacing and load arrow. Choose screw length for the stack and measured thread depth. Avoid bottoming out. Route slack wires toward pivot.
- Add a light foam cap over the saddle. Leave the center web and free end floating. With power off and horn removed check the path against the doll and base. Center the unloaded servo at 1500 µs before fitting the horizontal arm. Increasing pulse must lift the saddle. Reverse the pulse sign in Lift.h if needed. Test with a short sweep first.

Export again after edits using OpenSCAD 2021.01 or compatible.

```sh
cd mechanics
for p in arm bracket saddle; do
  openscad -D "part=\"$p\"" -o "$p.stl" lift.scad
done
```

Print the arm flat on its broad face. Print the bracket foot down and support the window bridge if needed. Use multiple solid perimeters, inspect layers and bolt seats, and reject flex or cracking. No load rating has been established.

## Expected travel and torque

At horizontal, full torso weight of 0.5–1 kg at x 100 mm needs about 4.9–9.8 N upward (500–1000 gram-force), or 5–10 kgf·cm at the shaft. At a **verified 6 V stall rating** of 20–25 kgf·cm that is 2–2.5× static margin at 1 kg and 4–5× at 0.5 kg. Theoretical stall force there is 19.6–24.5 N. Check the seller's 6 V data, since advertised torque can refer to higher voltage. Stall is unsuitable for continuous operation. Allow for the arm, friction, acceleration, heating and an uneven load. Start light and use brief holds.

A nominal 45° sweep raises the bare contact about 61 mm (100 sin 45° + 34.7 (cos 45° − 1)). This demonstrates shoulder lift. A full sitting motion depends on the doll geometry and may need a pre-inclined support. Calibrate in place at horizontal. The cell reads local bending force, which changes with angle, foam position and arm weight. The gram display approximates normal force and cannot establish absolute vertical force throughout travel.
