import type { Scenario, ScenarioState } from "./codeData";

const BASE_SPEED = 150;
const TURN_SPEED = 130;
const TURN_MS = 700;
const REVERSE_MS = 500;

export type Vars = Record<string, string | number | boolean>;
export type Step = { line: number; title: string; detail: string; vars: Vars };

// Mirror of loop() in assignment-2.ino, one executed line per step.
export function buildTrace(sc: Scenario): Step[] {
  const st: ScenarioState = structuredClone(sc.s);
  const out: Step[] = [];
  const add = (line: number, title: string, detail: string, vars: Vars = {}) =>
    out.push({ line, title, detail, vars });

  add(108, "loop() starts", "Arduino calls loop() again.", { now: st.now });
  add(109, "Read the clock", "now = millis().", { now: st.now });

  if (st.mode !== "FOLLOW") {
    add(112, "Maneuver active", "Skip sensing and decisions while a timed maneuver owns the robot.", {
      mode: st.mode,
    });
    if (st.mode === "PIVOT_LEFT") {
      add(113, "Drive the pivot", "Left wheel reverse, right wheel forward.", {
        left: -TURN_SPEED,
        right: TURN_SPEED,
      });
    } else if (st.mode === "PIVOT_RIGHT") {
      add(114, "Drive the pivot", "Left wheel forward, right wheel reverse.", {
        left: TURN_SPEED,
        right: -TURN_SPEED,
      });
    } else {
      add(115, "Drive reverse", "Both wheels backward.", {
        left: -TURN_SPEED,
        right: -TURN_SPEED,
      });
    }
    if (st.now < st.modeUntil) {
      add(117, "Timer not up", "now is before modeUntil, so keep driving this maneuver.", {
        now: st.now,
        modeUntil: st.modeUntil,
      });
      add(117, "return", "Leave loop(). Next pass repeats the same maneuver.");
      return out;
    }
    add(117, "Timer expired", "now has reached modeUntil — stop the maneuver.", {
      now: st.now,
      modeUntil: st.modeUntil,
    });
    add(119, "Stop wheels", "Both PWM outputs go to zero.", { ENA: 0, ENB: 0 });
    if (st.mode === "BACK_UP" && st.turnAfterReverse) {
      add(122, "Dead-end flag set", "This reverse was part of a dead end.", { turnAfterReverse: true });
      add(123, "Clear the flag", "The turn-around must happen only once.", { turnAfterReverse: false });
      add(124, "Start 180° turn", "PIVOT_LEFT for 2 × 700 ms.", {
        mode: "PIVOT_LEFT",
        modeUntil: st.now + 2 * TURN_MS,
      });
      add(125, "return", "The new pivot runs on the next loops.");
      return out;
    }
    add(128, "Back to FOLLOW", "Maneuver is done, resume normal behaviour.", { mode: "FOLLOW" });
    add(129, "Start settle window", "Ignore decisions until now + 300 ms.", { settleUntil: st.now + 300 });
    add(130, "Reset junction count", "openLeftCount = 0.", { openLeftCount: 0 });
    add(131, "Reset PID", "Clear integral, lastError and restart the clock.", {
      integral: 0,
      lastError: 0,
      lastTime: st.now,
    });
    add(132, "return", "No sensing on this loop.");
    return out;
  }

  add(112, "No maneuver", "mode is FOLLOW, so sense and decide normally.", { mode: "FOLLOW" });
  add(136, "Ping front", "readCm(sonarFront) returns f.", { f: st.f });
  add(137, "Ping left", "After 30 ms, readCm(sonarLeft) returns l.", { l: st.l });
  add(138, "Ping right", "After another 30 ms, readCm(sonarRight) returns r.", { r: st.r });

  const senseNow = st.now + 60;
  let dt = (senseNow - st.lastTime) / 1000;
  if (dt < 0.001) dt = 0.001;
  if (dt > 0.25) dt = 0.25;
  add(140, "Time after pings", "About 60 ms passed during the two delays.", { now: senseNow });
  add(141, "Compute dt", "Seconds since the last PD update.", { dt: +dt.toFixed(3) });
  add(142, "dt is usable", "Not zero, so no divide-by-zero.", { dt: +dt.toFixed(3) });
  add(143, "dt is capped", "Keep dt at or below 0.25 s.", { dt: +dt.toFixed(3) });
  add(144, "Save time", "lastTime = now.", { lastTime: senseNow });

  const leftOpen = st.l > 35;
  const rightOpen = st.r > 35;
  const frontWall = st.f < 12;
  add(146, "Is left open?", leftOpen ? "Left reading above 35 cm." : "Left reading at or below 35 cm — treat as a wall.", {
    l: st.l,
    leftOpen,
  });
  add(147, "Is right open?", rightOpen ? "Right reading above 35 cm." : "Right reading at or below 35 cm — treat as a wall.", {
    r: st.r,
    rightOpen,
  });
  add(148, "Wall ahead?", frontWall ? "Front reading below 12 cm." : "Front is clear.", {
    f: st.f,
    frontWall,
  });
  const newCount = leftOpen ? st.openLeftCount + 1 : 0;
  add(150, "Update junction count", leftOpen ? "Left open — count goes up." : "Left blocked — count resets.", {
    openLeftCount: newCount,
  });

  if (senseNow >= st.settleUntil) {
    add(153, "Decisions allowed", "Settle window has passed.", {
      now: senseNow,
      settleUntil: st.settleUntil,
    });
    if (frontWall) {
      add(154, "Front wall found", "Corner or dead end — decide before steering.", { frontWall: true });
      add(155, "Stop", "Wheels stop while the turn is chosen.", { ENA: 0, ENB: 0 });
      if (leftOpen) {
        add(156, "Left is open", "Left-Hand Rule: turn left.", {
          mode: "PIVOT_LEFT",
          modeUntil: senseNow + TURN_MS,
        });
        add(162, "return", "Skip PD this loop.");
        return out;
      }
      if (rightOpen) {
        add(157, "Only right is open", "Turn right.", {
          mode: "PIVOT_RIGHT",
          modeUntil: senseNow + TURN_MS,
        });
        add(162, "return", "Skip PD this loop.");
        return out;
      }
      add(158, "Both sides blocked", "Dead end.");
      add(159, "Set turn-around flag", "turnAfterReverse = true.", { turnAfterReverse: true });
      add(160, "Back up", "Start BACK_UP for 500 ms.", {
        mode: "BACK_UP",
        modeUntil: senseNow + REVERSE_MS,
      });
      add(162, "return", "Skip PD this loop.");
      return out;
    }
    if (newCount >= 4) {
      add(165, "Junction detected", "Four open-left loops in a row.", { openLeftCount: newCount });
      add(166, "Turn left", "Follow the wall that is now on the left.", {
        mode: "PIVOT_LEFT",
        modeUntil: senseNow + TURN_MS,
      });
      add(167, "return", "Skip PD this loop.");
      return out;
    }
    add(169, "No rule fired", "Front clear, left wall still present — keep following.");
  } else {
    add(153, "Still settling", "now is before settleUntil, so skip the Left-Hand Rule block.", {
      now: senseNow,
      settleUntil: st.settleUntil,
    });
  }

  const error = Math.max(-40, Math.min(40, st.l - st.r));
  add(174, "Compute error", "Left minus right, clamped to ±40 cm.", { l: st.l, r: st.r, error });
  st.integral = Math.max(-50, Math.min(50, st.integral + error * dt));
  add(175, "Update integral", "error × dt added, clamped. Ki is 0 so it does not affect output yet.", {
    integral: +st.integral.toFixed(2),
  });
  const derivative = (error - st.lastError) / dt;
  add(176, "Compute derivative", "How fast the error is changing.", {
    lastError: st.lastError,
    derivative: +derivative.toFixed(2),
  });
  add(177, "Remember error", "lastError = error for next loop.", { lastError: error });
  let corr = 4 * error + 0 * st.integral + 0.3 * derivative;
  corr = Math.max(-90, Math.min(90, corr));
  add(179, "Add P + I + D", "Kp=4, Ki=0, Kd=0.3, PID_SIGN=1.", {
    P: 4 * error,
    D: +(0.3 * derivative).toFixed(2),
  });
  add(180, "Clamp correction", "Keep it inside ±90.", { correction: +corr.toFixed(2) });
  add(182, "Split the wheels", "Subtract from left, add to right.", {
    leftWheel: +(BASE_SPEED - corr).toFixed(2),
    rightWheel: +(BASE_SPEED + corr).toFixed(2),
  });
  add(185, "Log to Serial", "Print front, left, right and correction.", {
    front: st.f,
    left: st.l,
    right: st.r,
    correction: +corr.toFixed(2),
  });
  return out;
}
