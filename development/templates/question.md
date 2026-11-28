
---
**Creation Date:** <% tp.file.creation_date() %>

--- 
**Type:** <% await tp.system.suggester(
    ["Physics", "Math", "Programming", "Game Engines", "Graphics", "Wolframe", "Other"],
    ["Physics", "Math", "Programming", "Game Engines", "Graphics", "Wolframe", "Other"]
) %>

**Level of Understanding:** <% await tp.system.suggester(
    ["Nothing", "Very little", "Some", "Most", "Almost everything", "Everything"],
    ["Nothing", "Very little", "Some", "Most", "Almost everything", "Everything"]
) %>

**Unknowns:** <% await tp.system.suggester(
    ["Nothing", "One thing", "A few things", "Several things", "A lot", "Almost everything"],
    ["Nothing", "One thing", "A few things", "Several things", "A lot", "Almost everything"]
) %>

**Status:** <% await tp.system.suggester(
    ["Open", "Closed", "Not sure"],
    ["Open", "Closed", "Not sure"]
) %>

<%*
let count = await tp.system.prompt("How many things don't you understand?");
%>

## Main question

- 

## What I don't understand

<%*
for (let i = 1; i <= count; i++) {
    tR += `### ${i}.\n\n`;
    tR += `**Question:**\n\n`;
    tR += `**What I currently think:**\n\n`;
    tR += `**Answer / Review:**\n\n`;
}
%>

## Assumptions

- 

## Review

### Most important question

- 

### What I understand now

- 

### What I was wrong about

- 

### What changed in my understanding

- 

### What still doesn't make sense

- 

### Key takeaway

- 

## Connections

- 

## Follow-up questions

- 