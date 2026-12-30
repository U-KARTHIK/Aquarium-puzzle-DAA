// =========================================================
// 1. PUZZLE DATASET (10 SOLVABLE + 2 UNSOLVABLE)
// =========================================================
const PUZZLES = [
  // --- SOLVABLE (1 to 10, sorted by grid size) ---
  {
    id: 1,
    name: "#Puzzle 1",
    category: "solvable",
    tag: "3 × 3",
    size: 3,
    tanks: Array.of(
      Array.of(1, 2, 3),
      Array.of(1, 2, 3),
      Array.of(1, 1, 3)
    ),
    rowClues: Array.of(1, 2, 3),
    colClues: Array.of(2, 1, 3)
  },
  {
    id: 2,
    name: "#Puzzle 2",
    category: "solvable",
    tag: "6 × 6",
    size: 6,
    tanks: Array.of(
         Array.of(1, 1, 2, 2, 3, 3),
        Array.of(1, 1, 2, 2, 2, 3),
        Array.of(1, 1, 4, 2, 2, 2),
        Array.of(1, 1, 5, 2, 2, 2),
        Array.of(6, 1, 5, 8, 8, 8),
        Array.of(6, 7, 7, 8, 8, 8)
    ),
    rowClues: Array.of(0, 6, 6, 5, 2, 4),
    colClues: Array.of(5, 4, 2, 4, 4, 4)
  },
  {
    id: 3,
    name: "#Puzzle 3",
    category: "solvable",
    tag: "6 × 6",
    size: 6,
    tanks: Array.of(
      Array.of(1, 2, 3, 4, 5, 6),
      Array.of(1, 1, 1, 6, 6, 6),
      Array.of(7, 7, 8, 8, 6, 6),
      Array.of(7, 7, 8, 9, 6, 10),
      Array.of(7, 7, 7, 9, 9, 9),
      Array.of(7, 7, 7, 9, 9, 9)
    ),
    rowClues: Array.of(1, 3, 2, 2, 3, 6),
    colClues: Array.of(5, 5, 3, 1, 2, 1)
  },
  {
    id: 4,
    name: "#Puzzle 4",
    category: "solvable",
    tag: "6 × 6",
    size: 6,
    tanks: Array.of(
      Array.of(1, 1, 1, 2, 2, 2),
      Array.of(1, 1, 1, 2, 2, 2),
      Array.of(3, 4, 1, 5, 5, 5),
      Array.of(3, 4, 6, 7, 8, 5),
      Array.of(3, 9, 10, 7, 8, 5),
      Array.of(11, 9, 12, 12, 8, 13)
    ),
    rowClues: Array.of(0, 0, 2, 4, 5, 2),
    colClues: Array.of(2, 2, 3, 2, 2, 2)
  },
  {
    id: 5,
    name: "#Puzzle 5",
    category: "solvable",
    tag: "6 × 6",
    size: 6,
    tanks: Array.of(
      Array.of(1, 1, 1, 2, 3, 3),
      Array.of(1, 1, 1, 1, 3, 3),
      Array.of(4, 4, 5, 1, 3, 3),
      Array.of(4, 4, 4, 1, 3, 6),
      Array.of(7, 7, 7, 7, 8, 8),
      Array.of(7, 7, 7, 8, 8, 8)
    ),
    rowClues: Array.of(1, 4, 3, 3, 4, 6),
    colClues: Array.of(3, 3, 3, 6, 3, 3)
  },
  {
    id: 6,
    name: "#Puzzle 6",
    category: "solvable",
    tag: "7 × 7",
    size: 7,
    tanks: Array.of(
        Array.of(1, 1, 1, 1, 2, 2, 2),
      Array.of(1, 1, 1, 1, 2, 2, 2),
      Array.of(1, 1, 1, 1, 3, 3, 4),
      Array.of(1, 1, 1, 5, 3, 6, 4),
      Array.of(7, 7, 5, 5, 5, 6, 4),
      Array.of(7, 7, 8, 8, 8, 8, 9),
      Array.of(7, 8, 8, 8, 8, 8, 9)
    ),
    rowClues: Array.of(3, 7, 5, 4, 2, 0, 7),
    colClues: Array.of(4, 4, 4, 3, 3, 4, 6)
  },
  {
    id: 7,
    name: "#Puzzle 7",
    category: "solvable",
    tag: "8 × 8",
    size: 8,
    tanks: Array.of(
        Array.of(1, 1, 1, 2, 3, 3, 3, 4),
        Array.of(1, 1, 5, 5, 3, 3, 4, 4),
        Array.of(6, 1, 1, 5, 5, 4, 4, 4),
        Array.of(6, 1, 5, 5, 5, 4, 4, 4),
        Array.of(6, 6, 6, 7, 8, 8, 4, 13),
        Array.of(6, 7, 7, 7, 9, 9, 9, 13),
        Array.of(7, 7, 7, 7, 9, 11, 11, 12),
        Array.of(7, 7, 7, 7, 9, 10, 11, 12)
    ),
    rowClues: Array.of(7, 4, 6, 5, 7, 2, 0, 2),
    colClues: Array.of(6, 5, 3, 1, 3, 6, 4, 5)
  },
  {
    id: 8,
    name: "#Puzzle 8",
    category: "solvable",
    tag: "8 × 8",
    size: 8,
    tanks: Array.of(
      Array.of(1, 2, 3, 3, 4, 5, 5, 6),
      Array.of(1, 1, 3, 3, 3, 3, 7, 6),
      Array.of(8, 8, 3, 9, 9, 3, 6, 6),
      Array.of(8, 8, 9, 9, 9, 9, 9, 10),
      Array.of(8, 11, 11, 9, 9, 9, 9, 9),
      Array.of(11, 11, 11, 11, 12, 13, 9, 9),
      Array.of(11, 11, 11, 11, 13, 13, 9, 9),
      Array.of(11, 11, 11, 11, 14, 14, 15, 16)
    ),
    rowClues: Array.of(1, 8, 4, 1, 1, 3, 4, 8),
    colClues: Array.of(4, 2, 3, 2, 4, 4, 5, 6)
  },
  
  // --- UNSOLVABLE (11 and 12) ---
  {
    id: 9,
    name: "#Puzzle 9",
    category: "unsolvable",
    tag: "4 × 4",
    size: 4,
    tanks: Array.of(
      Array.of(1, 1, 2, 2),
      Array.of(1, 1, 2, 2),
      Array.of(3, 3, 4, 4),
      Array.of(3, 3, 4, 4)
    ),
    rowClues: Array.of(1, 1, 1, 1),
    colClues: Array.of(2, 2, 2, 2)
  },
  {
    id: 10,
    name: "#Puzzle 10",
    category: "unsolvable",
    tag: "4 × 4",
    size: 4,
    tanks: Array.of(
      Array.of(1, 3, 3, 3),
      Array.of(1, 2, 2, 3),
      Array.of(1, 2, 2, 3),
      Array.of(1, 1, 3, 3)
    ),
    rowClues: Array.of(3, 0, 2, 2),
    colClues: Array.of(1, 3, 2, 1)
  }
];



// =========================================================
// 2. APPLICATION STATE
// =========================================================
let currentPuzzle = PUZZLES[0];
let currentMode = "user";
let selectedAlgo = "bt1";
let userGrid = [];
let traceSteps = [];
let traceIndex = 0;
let timerId = null;
let isPlaying = false;

const FORMULAS = {
  bt1: "Row-Centric BT: Row Clue = Σ |Segᵢ|  ∧  !tankStopped[id]  ∧  colWater[c] ≤ colClue[c]",
  bt2: "Tank-Centric BT: Fill bottom rows [0..h] per tank  ∧  rowWater[r] ≤ rowClue[r]  ∧  colWater[c] ≤ colClue[c]",
  bb1: "Priority P(S) = Σ |RowTarget[i] - CurRow[i]| + Σ |ColTarget[j] - CurCol[j]|  |  Bound: Min ≤ Target ≤ Max",
  bb2: "DFS B&B: Cutoff cut ∈ [0..R]  |  Bound: curCount ≤ Target ≤ curCount + maxRemaining"
};

// =========================================================
// 3. GALLERY & NAVIGATION
// =========================================================
function createPuzzleCard(p) {
  const card = document.createElement("div");
  card.className = "puzzle-card";
  card.onclick = () => loadPuzzle(p);

  const title = document.createElement("h3");
  title.textContent = p.name;

  const preview = document.createElement("div");
  preview.className = "mini-preview";
  preview.style.gridTemplateColumns = "repeat(" + p.size + ", 1fr)";

  for (let r = 0; r < p.size; r++) {
    for (let c = 0; c < p.size; c++) {
      const mc = document.createElement("div");
      mc.className = "mini-cell";
      const t = p.tanks[r][c];
      if (r === 0 || p.tanks[r - 1][c] !== t) mc.style.borderTop = "2px solid #334155";
      if (c === 0 || p.tanks[r][c - 1] !== t) mc.style.borderLeft = "2px solid #334155";
      preview.appendChild(mc);
    }
  }

  const tag = document.createElement("span");
  tag.textContent = p.tag;

  card.append(title, preview, tag);
  return card;
}

function renderGallery() {
  const solvableGallery = document.getElementById("solvable-gallery");
  const unsolvableGallery = document.getElementById("unsolvable-gallery");
  solvableGallery.innerHTML = "";
  unsolvableGallery.innerHTML = "";

  PUZZLES.forEach((p) => {
    const card = createPuzzleCard(p);
    if (p.category === "unsolvable") {
      unsolvableGallery.appendChild(card);
    } else {
      solvableGallery.appendChild(card);
    }
  });
}

function loadPuzzle(puzzle) {
  stopPlayback();
  currentPuzzle = puzzle;
  document.getElementById("home-view").style.display = "none";
  document.getElementById("game-view").style.display = "flex";
  document.getElementById("puzzle-title").textContent = puzzle.name;
  document.getElementById("puzzle-tag").textContent = puzzle.tag;
  resetBoard();
}

function goHome() {
  stopPlayback();
  document.getElementById("game-view").style.display = "none";
  document.getElementById("home-view").style.display = "block";
}

function setMode(mode) {
  stopPlayback();
  currentMode = mode;
  document.getElementById("btn-user-mode").classList.toggle("active", mode === "user");
  document.getElementById("btn-comp-mode").classList.toggle("active", mode === "computer");

  document.getElementById("user-controls").style.display = mode === "user" ? "flex" : "none";
  document.getElementById("comp-nav-controls").style.display = mode === "computer" ? "flex" : "none";
  document.getElementById("computer-panel").style.display = mode === "computer" ? "flex" : "none";
  resetBoard();
}

function selectAlgo(algo) {
  stopPlayback();
  selectedAlgo = algo;
  document.querySelectorAll(".algo-btn").forEach((b) => b.classList.remove("active"));
  document.getElementById(`algo-${algo}`).classList.add("active");
  document.getElementById("formula-box").textContent = FORMULAS[algo];
  resetBoard();
}

// =========================================================
// 4. GRID RENDERING & USER INTERACTION
// =========================================================
function resetBoard() {
  stopPlayback();
  const n = currentPuzzle.size;
  userGrid = Array.from({ length: n }, () => Array(n).fill(false));
  traceSteps = [];
  traceIndex = 0;
  hideStatus();
  document.getElementById("stat-nodes").textContent = "0";
  document.getElementById("stat-prunes").textContent = "0";
  document.getElementById("stat-time").textContent = "0.00 ms";
  document.getElementById("explanation-text").textContent =
    "Click Solve or Step to trace the selected algorithm.";
  renderBoard(userGrid);
}

function renderBoard(gridState, pruneRow = -1) {
  const n = currentPuzzle.size;
  const cellPx = n >= 9 ? 38 : (n >= 7 ? 44 : 52);
  const wrapper = document.getElementById("grid-wrapper");
  wrapper.innerHTML = "";
  wrapper.style.gridTemplateColumns = "36px auto";

  const corner = document.createElement("div");
  wrapper.appendChild(corner);

  const colBar = document.createElement("div");
  colBar.style.display = "grid";
  colBar.style.gridTemplateColumns = "repeat(" + n + ", " + cellPx + "px)";
  for (let c = 0; c < n; c++) {
    const count = gridState.reduce((acc, row) => acc + (row[c] ? 1 : 0), 0);
    const clueDiv = document.createElement("div");
    clueDiv.className = "clue";
    clueDiv.style.width = cellPx + "px";
    clueDiv.textContent = currentPuzzle.colClues[c];
    if (count === currentPuzzle.colClues[c]) clueDiv.classList.add("satisfied");
    if (count > currentPuzzle.colClues[c]) clueDiv.classList.add("overflow");
    colBar.appendChild(clueDiv);
  }
  wrapper.appendChild(colBar);

  const rowBar = document.createElement("div");
  rowBar.style.display = "grid";
  rowBar.style.gridTemplateRows = "repeat(" + n + ", " + cellPx + "px)";
  for (let r = 0; r < n; r++) {
    const count = gridState[r].filter(Boolean).length;
    const clueDiv = document.createElement("div");
    clueDiv.className = "clue";
    clueDiv.style.height = cellPx + "px";
    clueDiv.textContent = currentPuzzle.rowClues[r];
    if (count === currentPuzzle.rowClues[r]) clueDiv.classList.add("satisfied");
    if (count > currentPuzzle.rowClues[r]) clueDiv.classList.add("overflow");
    rowBar.appendChild(clueDiv);
  }
  wrapper.appendChild(rowBar);

  const boardDiv = document.createElement("div");
  boardDiv.className = "board-cells";
  boardDiv.style.gridTemplateColumns = "repeat(" + n + ", " + cellPx + "px)";

  for (let r = 0; r < n; r++) {
    for (let c = 0; c < n; c++) {
      const cell = document.createElement("div");
      cell.className = "cell" + (gridState[r][c] ? " water" : "");
      cell.style.width = cellPx + "px";
      cell.style.height = cellPx + "px";
      if (r === pruneRow) cell.classList.add("flash-prune");

      const t = currentPuzzle.tanks[r][c];

      if (r > 0 && currentPuzzle.tanks[r - 1][c] !== t) {
        cell.style.borderTop = "3px solid #1e293b";
      } else if (r > 0) {
        cell.style.borderTop = "1px solid #e2e8f0";
      }

      if (c > 0 && currentPuzzle.tanks[r][c - 1] !== t) {
        cell.style.borderLeft = "3px solid #1e293b";
      } else if (c > 0) {
        cell.style.borderLeft = "1px solid #e2e8f0";
      }

      cell.onclick = () => {
        if (currentMode !== "user") return;
        userGrid[r][c] = !userGrid[r][c];
        hideStatus();
        renderBoard(userGrid);
      };

      boardDiv.appendChild(cell);
    }
  }
  wrapper.appendChild(boardDiv);
}
function showStatus(msg, type) {
  const banner = document.getElementById("status-banner");
  banner.textContent = msg;
  banner.className = "status-banner " + type;
}

function hideStatus() {
  const banner = document.getElementById("status-banner");
  banner.className = "status-banner";
}

// =========================================================
// 5. REAL C++ BACKEND BRIDGE (NO JS SOLVERS)
// =========================================================
async function callCppBackend(algoId, puzzle) {
  const response = await fetch("/api/solve", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ algo: algoId, puzzle: puzzle })
  });
  const data = await response.json();
  if (!response.ok || data.error) {
    throw new Error(data.error || "C++ backend failed");
  }
  return data;
}

async function checkUserSolution() {
  try {
    showStatus("Verifying against C++ solver (/tmp/bt1)...", "win");
    const res = await callCppBackend("bt1", currentPuzzle);

    if (!res.solved) {
      showStatus("C++ Solver confirmed this puzzle has NO valid solution!", "err");
      return;
    }

    const n = currentPuzzle.size;
    for (let r = 0; r < n; r++) {
      for (let c = 0; c < n; c++) {
        if (Boolean(userGrid[r][c]) !== Boolean(res.finalGrid[r][c])) {
          showStatus("Not quite! Does not match the C++ solver's exact output yet.", "err");
          return;
        }
      }
    }
    showStatus("Matched! Your solution matches the C++ solver's exact output!", "win");
  } catch (err) {
    showStatus(err.message, "err");
  }
}


// =========================================================
// 6. STEP-BY-STEP ANIMATION & SPEED CONTROLLER
// =========================================================
function getDelayMs() {
  const val = Number(document.getElementById("speed-slider").value);
  const label = document.getElementById("speed-label");
  if (val < 30) label.textContent = "Slow";
  else if (val < 75) label.textContent = "Normal";
  else label.textContent = "Fast";
  return Math.max(25, 850 - val * 8);
}

document.getElementById("speed-slider").addEventListener("input", () => {
  getDelayMs();
  if (isPlaying) {
    clearInterval(timerId);
    timerId = setInterval(advanceTrace, getDelayMs());
  }
});

async function prepareTraceIfNeeded() {
  if (traceSteps.length > 0) return true;

  document.getElementById("explanation-text").textContent =
    "Running compiled C++ binary (" + selectedAlgo + ")...";

  try {
    const res = await callCppBackend(selectedAlgo, currentPuzzle);
    traceSteps = res.steps;
    traceIndex = 0;
    document.getElementById("stat-time").textContent = res.timeMs.toFixed(3) + " ms";
    return true;
  } catch (err) {
    showStatus(err.message, "err");
    document.getElementById("explanation-text").textContent = err.message;
    return false;
  }
}

function advanceTrace() {
  const sliderVal = Number(document.getElementById("speed-slider").value);
  const autoSkip = Math.max(1, Math.floor(traceSteps.length / 120));
  const stride = sliderVal > 75 ? autoSkip : (sliderVal > 30 ? Math.max(1, Math.floor(autoSkip / 4)) : 1);
  traceIndex = Math.min(traceSteps.length - 1, traceIndex + stride - 1);

  if (traceIndex >= traceSteps.length) {
    stopPlayback();
    return;
  }
  const step = traceSteps[traceIndex++];
  renderBoard(step.grid, step.pruneRow);
  document.getElementById("stat-nodes").textContent = step.nodes;
  document.getElementById("stat-prunes").textContent = step.prunes;
  document.getElementById("explanation-text").textContent = step.text;

  if (traceIndex === traceSteps.length) {
    stopPlayback();
    const isSolved = step.text.indexOf("Solved!") !== -1;
    showStatus(step.text, isSolved ? "win" : "err");
  }
}

async function startOrTogglePlay() {
  if (isPlaying) {
    stopPlayback();
    return;
  }
  hideStatus();
  const ready = await prepareTraceIfNeeded();
  if (!ready) return;

  if (traceIndex >= traceSteps.length) traceIndex = 0;
  isPlaying = true;
  document.getElementById("btn-run").textContent = "⏸ Pause";
  timerId = setInterval(advanceTrace, getDelayMs());
}

async function stepForward() {
  stopPlayback();
  hideStatus();
  const ready = await prepareTraceIfNeeded();
  if (!ready) return;

  if (traceIndex < traceSteps.length) advanceTrace();
}

function stopPlayback() {
  isPlaying = false;
  clearInterval(timerId);
  document.getElementById("btn-run").textContent = "▶ Solve";
}

// =========================================================
// 7. SIDE-BY-SIDE C++ COMPARISON MODAL
// =========================================================
async function openCompareModal() {
  stopPlayback();
  document.getElementById("compare-puzzle-name").textContent =
    currentPuzzle.name + " (" + currentPuzzle.tag + ")";
  const tbody = document.getElementById("compare-tbody");
  tbody.innerHTML = "<tr><td colspan='5'>Executing compiled C++ binaries...</td></tr>";
  document.getElementById("compare-modal").style.display = "flex";

  const algos = [
    { id: "bt1", name: "Backtracking 1 (./bt1 — Row-Centric)" },
    { id: "bt2", name: "Backtracking 2 (./bt2 — Teammate)" },
    { id: "bb1", name: "Branch & Bound 1 (./bb1 — Best-First)" },
    { id: "bb2", name: "Branch & Bound 2 (./bb2 — Teammate)" }
  ];

  tbody.innerHTML = "";
  for (const a of algos) {
    const tr = document.createElement("tr");
    try {
      const res = await callCppBackend(a.id, currentPuzzle);
      tr.innerHTML =
        "<td><strong>" + a.name + "</strong></td>" +
        "<td>" + (res.solved ? "Solved" : "Unsolvable") + "</td>" +
        "<td>" + res.nodes + "</td>" +
        "<td>" + res.prunes + "</td>" +
        "<td>" + res.timeMs.toFixed(3) + " ms</td>";
    } catch (err) {
      tr.innerHTML =
        "<td><strong>" + a.name + "</strong></td>" +
        "<td colspan='4' style='color:#fca5a5;'>" + err.message + "</td>";
    }
    tbody.appendChild(tr);
  }
}

function closeCompareModal() {
  document.getElementById("compare-modal").style.display = "none";
}

renderGallery();
