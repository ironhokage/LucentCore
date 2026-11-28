
**Creation Date:** <% tp.file.creation_date() %>

**Subject:** <% await tp.system.suggester(  
["Physics", "Math", "Programming", "Game Engines", "Graphics", "Wolframe", "Other"],  
["Physics", "Math", "Programming", "Game Engines", "Graphics", "Wolframe", "Other"]  
) %>

<%*  
const types = [  
"GitHub",  
"YouTube",  
"Blog/Website",  
"PDFs/E-Books",  
"Other"  
];

const count = Number(await tp.system.prompt("How many resources?")) || 1;

tR += `\n**Resources:**\n`;

for (let i = 1; i <= count; i++) {  
const type = await tp.system.suggester(  
types,  
types,  
false,  
`Type for Resource ${i}`  
);

const name = await tp.system.prompt(`Name for Resource ${i}`);
const link = await tp.system.prompt(`URL for Resource ${i}`);

tR += `\n### ${i}. ${name || `Resource ${i}`}\n`;
tR += `- **Type:** ${type || "Other"}\n`;
tR += `- **Link:** ${link || ""}\n`;

}

tR += `\n**Notes:**\n`;  
%>